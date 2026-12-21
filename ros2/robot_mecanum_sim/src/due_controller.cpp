#include "robot_mecanum_sim/due_controller.hpp"

#include <limits>

#include "hardware_interface/types/hardware_interface_type_values.hpp"
#include "pluginlib/class_list_macros.hpp"

namespace robot_mecanum_sim
{

using controller_interface::CallbackReturn;
using controller_interface::InterfaceConfiguration;
using sensor_msgs::msg::BatteryState;

CallbackReturn DueController::on_init()
{
  auto_declare<std::vector<std::string>>(
    "joints", {"fl_wheel_joint", "fr_wheel_joint", "rl_wheel_joint", "rr_wheel_joint"});
  auto_declare<double>("motor_r", MotorParams{}.R);
  auto_declare<double>("motor_kt", MotorParams{}.Kt);
  const Wheels ke = MotorParams{}.Ke;
  auto_declare<std::vector<double>>("motor_ke", {ke.begin(), ke.end()});
  // Se puede cambiar en marcha para probar el aviso y el corte por descarga.
  auto_declare<double>("battery_voltage", 15.2);
  auto_declare<double>("regulator_efficiency", regulator_efficiency_);
  return CallbackReturn::SUCCESS;
}

InterfaceConfiguration DueController::command_interface_configuration() const
{
  InterfaceConfiguration conf{controller_interface::interface_configuration_type::INDIVIDUAL, {}};
  for (const auto & joint : joints_) {
    conf.names.push_back(joint + "/" + hardware_interface::HW_IF_EFFORT);
  }
  return conf;
}

InterfaceConfiguration DueController::state_interface_configuration() const
{
  InterfaceConfiguration conf{controller_interface::interface_configuration_type::INDIVIDUAL, {}};
  for (const auto & joint : joints_) {
    conf.names.push_back(joint + "/" + hardware_interface::HW_IF_POSITION);
    conf.names.push_back(joint + "/" + hardware_interface::HW_IF_VELOCITY);
  }
  return conf;
}

CallbackReturn DueController::on_configure(const rclcpp_lifecycle::State &)
{
  joints_ = get_node()->get_parameter("joints").as_string_array();
  const auto ke = get_node()->get_parameter("motor_ke").as_double_array();
  if (joints_.size() != kWheels || ke.size() != kWheels) {
    RCLCPP_ERROR(get_node()->get_logger(), "'joints' y 'motor_ke' deben tener 4 valores (FL, FR, RL, RR).");
    return CallbackReturn::ERROR;
  }
  MotorParams motor;
  motor.R = get_node()->get_parameter("motor_r").as_double();
  motor.Kt = get_node()->get_parameter("motor_kt").as_double();
  for (size_t i = 0; i < kWheels; ++i) {motor.Ke[i] = ke[i];}
  regulator_efficiency_ = get_node()->get_parameter("regulator_efficiency").as_double();
  if (motor.R <= 0.0 || regulator_efficiency_ <= 0.0) {
    RCLCPP_ERROR(get_node()->get_logger(), "'motor_r' y 'regulator_efficiency' deben ser positivos.");
    return CallbackReturn::ERROR;
  }
  due_ = DueModel(motor);

  // Nombres absolutos: son los del Due real, aunque este nodo viva en el espacio de nombres del simulador.
  auto node = get_node();
  wheel_cmd_sub_ = node->create_subscription<std_msgs::msg::Float32MultiArray>(
    "/wheel_cmd", rclcpp::SystemDefaultsQoS(), [this](const std_msgs::msg::Float32MultiArray & msg) {
      if (msg.data.size() < kWheels) {return;}
      std::lock_guard<std::mutex> lock(mutex_);
      due_.onWheelCmd({msg.data[0], msg.data[1], msg.data[2], msg.data[3]}, now_s_);
    });
  cmd_vel_sub_ = node->create_subscription<geometry_msgs::msg::Twist>(
    "/cmd_vel", rclcpp::SystemDefaultsQoS(), [this](const geometry_msgs::msg::Twist & msg) {
      std::lock_guard<std::mutex> lock(mutex_);
      due_.onCmdVel(
        {static_cast<float>(msg.linear.x), static_cast<float>(msg.linear.y), static_cast<float>(msg.angular.z)},
        now_s_);
    });
  wheel_state_pub_ = node->create_publisher<std_msgs::msg::Float32MultiArray>("/wheel_state", 10);
  odom_pub_ = node->create_publisher<geometry_msgs::msg::Twist>("/odom_twist", 10);
  battery_pub_ = node->create_publisher<BatteryState>("/battery_state", 10);
  return CallbackReturn::SUCCESS;
}

CallbackReturn DueController::on_activate(const rclcpp_lifecycle::State &)
{
  Wheels position{}, velocity{};
  if (!readWheels(position, velocity)) {
    RCLCPP_ERROR(get_node()->get_logger(), "El simulador no da el estado de las ruedas.");
    return CallbackReturn::ERROR;
  }
  std::lock_guard<std::mutex> lock(mutex_);
  due_.begin(position, get_node()->get_parameter("battery_voltage").as_double());
  since_step_s_ = 0.0;
  return CallbackReturn::SUCCESS;
}

CallbackReturn DueController::on_deactivate(const rclcpp_lifecycle::State &)
{
  setTorque({});
  return CallbackReturn::SUCCESS;
}

controller_interface::return_type DueController::update(const rclcpp::Time & time, const rclcpp::Duration &)
{
  Wheels position{}, velocity{};
  if (!readWheels(position, velocity)) {return controller_interface::return_type::ERROR;}

  constexpr double step_s = CONTROL_PERIOD_US * 1e-6;
  std::lock_guard<std::mutex> lock(mutex_);
  // El reloj del Due avanza con los pasos del simulador, no con 'time' y 'period': el controller_manager los saca de
  // /clock, que llega cada 10 ms y no paso a paso, y la velocidad de los encoders saldría a saltos.
  const double dt = 1.0 / get_update_rate();
  now_s_ += dt;
  since_step_s_ += dt;
  if (since_step_s_ >= step_s - 1e-6) {
    since_step_s_ -= step_s;
    const double battery_v = get_node()->get_parameter("battery_voltage").as_double();
    due_.controlStep(position, battery_v, now_s_);
    publish(time, battery_v);
  }
  // El par se recalcula en cada paso del simulador: la fuerza contraelectromotriz no espera a los 25 ms del Due.
  setTorque(due_.motorTorque(velocity));
  return controller_interface::return_type::OK;
}

bool DueController::readWheels(Wheels & position, Wheels & velocity) const
{
  for (size_t i = 0; i < kWheels; ++i) {
    position[i] = state_interfaces_[2 * i].get_value();
    velocity[i] = state_interfaces_[2 * i + 1].get_value();
    if (!std::isfinite(position[i]) || !std::isfinite(velocity[i])) {return false;}
  }
  return true;
}

void DueController::setTorque(const Wheels & torque)
{
  for (size_t i = 0; i < kWheels; ++i) {
    if (!command_interfaces_[i].set_value(torque[i])) {
      RCLCPP_WARN_THROTTLE(
        get_node()->get_logger(), *get_node()->get_clock(), 2000, "No se pudo mandar el par a '%s'.",
        joints_[i].c_str());
    }
  }
}

void DueController::publish(const rclcpp::Time & time, double battery_v)
{
  std_msgs::msg::Float32MultiArray state;  // 40 Hz
  state.data.assign(due_.positions(), due_.positions() + kWheels);
  state.data.insert(state.data.end(), due_.velocities(), due_.velocities() + kWheels);
  wheel_state_pub_->publish(state);

  if (due_.cycle() % 2 == 0) {  // 20 Hz
    const Twist2D v = due_.odometry();
    geometry_msgs::msg::Twist odom;
    odom.linear.x = v.vx;
    odom.linear.y = v.vy;
    odom.angular.z = v.wz;
    odom_pub_->publish(odom);
  }

  if (due_.cycle() % 40 == 0) {  // 1 Hz
    const auto & battery = due_.battery();
    const float nan = std::numeric_limits<float>::quiet_NaN();
    BatteryState msg;
    msg.header.stamp = time;
    msg.header.frame_id = "base_link";
    msg.voltage = battery.voltage();
    // El INA226 está antes del regulador: corriente de batería = potencia de los motores / rendimiento / tensión.
    msg.current = battery_v > 1.0 ?
      static_cast<float>(-due_.motorPower() / regulator_efficiency_ / battery_v) : 0.0F;
    msg.percentage = battery.percentage();
    msg.present = battery.state() != BatteryMonitor::State::ABSENT;
    msg.temperature = msg.charge = msg.capacity = msg.design_capacity = nan;
    msg.cell_voltage.assign(battery.cells(), battery.cellVoltage());
    msg.power_supply_technology = BatteryState::POWER_SUPPLY_TECHNOLOGY_LIPO;
    msg.power_supply_status = BatteryState::POWER_SUPPLY_STATUS_DISCHARGING;
    switch (battery.state()) {
      case BatteryMonitor::State::CUTOFF:
        msg.power_supply_health = BatteryState::POWER_SUPPLY_HEALTH_DEAD;
        RCLCPP_ERROR(get_node()->get_logger(), "Corte por bateria: motores desactivados");
        break;
      case BatteryMonitor::State::ABSENT:
        msg.power_supply_health = BatteryState::POWER_SUPPLY_HEALTH_UNKNOWN;
        break;
      case BatteryMonitor::State::WARNING:
        RCLCPP_WARN(get_node()->get_logger(), "Bateria baja");
        [[fallthrough]];
      default:
        msg.power_supply_health = BatteryState::POWER_SUPPLY_HEALTH_GOOD;
    }
    battery_pub_->publish(msg);
  }
}

}  // namespace robot_mecanum_sim

PLUGINLIB_EXPORT_CLASS(robot_mecanum_sim::DueController, controller_interface::ControllerInterface)
