#include "robot_mecanum_hardware/robot_mecanum_system.hpp"

#include <cmath>
#include <limits>

#include "hardware_interface/types/hardware_interface_type_values.hpp"
#include "pluginlib/class_list_macros.hpp"

namespace robot_mecanum_hardware
{

namespace
{
const rclcpp::Logger kLogger = rclcpp::get_logger("RobotMecanumSystem");
}

hardware_interface::CallbackReturn RobotMecanumSystem::on_init(const hardware_interface::HardwareInfo & info)
{
  if (hardware_interface::SystemInterface::on_init(info) != hardware_interface::CallbackReturn::SUCCESS) {
    return hardware_interface::CallbackReturn::ERROR;
  }

  if (info_.joints.size() != kWheels) {
    RCLCPP_FATAL(kLogger, "Se esperan 4 juntas (FL, FR, RL, RR) y hay %zu.", info_.joints.size());
    return hardware_interface::CallbackReturn::ERROR;
  }
  for (const auto & joint : info_.joints) {
    if (joint.command_interfaces.size() != 1 ||
      joint.command_interfaces[0].name != hardware_interface::HW_IF_VELOCITY)
    {
      RCLCPP_FATAL(kLogger, "La junta '%s' debe tener una única interfaz de mando 'velocity'.", joint.name.c_str());
      return hardware_interface::CallbackReturn::ERROR;
    }
    if (joint.state_interfaces.size() != 2 ||
      joint.state_interfaces[0].name != hardware_interface::HW_IF_POSITION ||
      joint.state_interfaces[1].name != hardware_interface::HW_IF_VELOCITY)
    {
      RCLCPP_FATAL(kLogger, "La junta '%s' debe tener interfaces de estado 'position' y 'velocity'.",
        joint.name.c_str());
      return hardware_interface::CallbackReturn::ERROR;
    }
  }

  const auto & p = info_.hardware_parameters;
  if (p.count("cmd_topic")) {cmd_topic_ = p.at("cmd_topic");}
  if (p.count("state_topic")) {state_topic_ = p.at("state_topic");}
  if (p.count("state_timeout")) {state_timeout_s_ = std::stod(p.at("state_timeout"));}

  hw_positions_.fill(0.0);
  hw_velocities_.fill(0.0);
  hw_commands_.fill(0.0);
  return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::CallbackReturn RobotMecanumSystem::on_configure(const rclcpp_lifecycle::State &)
{
  bridge_node_ = std::make_shared<rclcpp::Node>("robot_mecanum_hardware_bridge");
  cmd_pub_ = bridge_node_->create_publisher<std_msgs::msg::Float32MultiArray>(cmd_topic_, rclcpp::SystemDefaultsQoS());
  state_sub_ = bridge_node_->create_subscription<std_msgs::msg::Float32MultiArray>(
    state_topic_, rclcpp::SensorDataQoS(),
    [this](const std_msgs::msg::Float32MultiArray::SharedPtr msg) {
      if (msg->data.size() < 2 * kWheels) {
        RCLCPP_WARN_THROTTLE(kLogger, steady_clock_, 2000, "wheel_state con %zu valores; se esperan 8.",
          msg->data.size());
        return;
      }
      std::lock_guard<std::mutex> lock(state_mutex_);
      for (size_t i = 0; i < kWheels; ++i) {
        rx_positions_[i] = msg->data[i];
        rx_velocities_[i] = msg->data[kWheels + i];
      }
      last_state_time_ = steady_clock_.now();
      received_state_ = true;
    });

  executor_ = std::make_shared<rclcpp::executors::SingleThreadedExecutor>();
  executor_->add_node(bridge_node_);
  executor_thread_ = std::thread([this]() {executor_->spin();});

  RCLCPP_INFO(kLogger, "Puente ros2serial listo: publica '%s', escucha '%s'.", cmd_topic_.c_str(),
    state_topic_.c_str());
  return hardware_interface::CallbackReturn::SUCCESS;
}

void RobotMecanumSystem::stopBridge()
{
  if (executor_) {executor_->cancel();}
  if (executor_thread_.joinable()) {executor_thread_.join();}
  state_sub_.reset();
  cmd_pub_.reset();
  executor_.reset();
  bridge_node_.reset();
}

hardware_interface::CallbackReturn RobotMecanumSystem::on_cleanup(const rclcpp_lifecycle::State &)
{
  stopBridge();
  return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::CallbackReturn RobotMecanumSystem::on_activate(const rclcpp_lifecycle::State &)
{
  hw_commands_.fill(0.0);
  publishCommand(hw_commands_);
  return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::CallbackReturn RobotMecanumSystem::on_deactivate(const rclcpp_lifecycle::State &)
{
  hw_commands_.fill(0.0);
  publishCommand(hw_commands_);
  return hardware_interface::CallbackReturn::SUCCESS;
}

std::vector<hardware_interface::StateInterface> RobotMecanumSystem::export_state_interfaces()
{
  std::vector<hardware_interface::StateInterface> interfaces;
  for (size_t i = 0; i < kWheels; ++i) {
    interfaces.emplace_back(info_.joints[i].name, hardware_interface::HW_IF_POSITION, &hw_positions_[i]);
    interfaces.emplace_back(info_.joints[i].name, hardware_interface::HW_IF_VELOCITY, &hw_velocities_[i]);
  }
  return interfaces;
}

std::vector<hardware_interface::CommandInterface> RobotMecanumSystem::export_command_interfaces()
{
  std::vector<hardware_interface::CommandInterface> interfaces;
  for (size_t i = 0; i < kWheels; ++i) {
    interfaces.emplace_back(info_.joints[i].name, hardware_interface::HW_IF_VELOCITY, &hw_commands_[i]);
  }
  return interfaces;
}

hardware_interface::return_type RobotMecanumSystem::read(const rclcpp::Time &, const rclcpp::Duration &)
{
  std::lock_guard<std::mutex> lock(state_mutex_);
  if (!received_state_) {
    RCLCPP_WARN_THROTTLE(kLogger, steady_clock_, 5000,
      "Sin datos en '%s'. ¿Está corriendo rosserial_server y el Due conectado?", state_topic_.c_str());
    return hardware_interface::return_type::OK;
  }
  const double age = (steady_clock_.now() - last_state_time_).seconds();
  if (age > state_timeout_s_) {
    RCLCPP_WARN_THROTTLE(kLogger, steady_clock_, 2000, "wheel_state lleva %.2f s sin llegar.", age);
    hw_velocities_.fill(0.0);  // no inventar velocidades: la odometría se detiene
    return hardware_interface::return_type::OK;
  }
  hw_positions_ = rx_positions_;
  hw_velocities_ = rx_velocities_;
  return hardware_interface::return_type::OK;
}

hardware_interface::return_type RobotMecanumSystem::write(const rclcpp::Time &, const rclcpp::Duration &)
{
  publishCommand(hw_commands_);
  return hardware_interface::return_type::OK;
}

void RobotMecanumSystem::publishCommand(const std::array<double, kWheels> & cmd)
{
  if (!cmd_pub_) {return;}
  std_msgs::msg::Float32MultiArray msg;
  msg.data.resize(kWheels);
  for (size_t i = 0; i < kWheels; ++i) {
    msg.data[i] = std::isfinite(cmd[i]) ? static_cast<float>(cmd[i]) : 0.0f;
  }
  cmd_pub_->publish(msg);
}

}  // namespace robot_mecanum_hardware

PLUGINLIB_EXPORT_CLASS(robot_mecanum_hardware::RobotMecanumSystem, hardware_interface::SystemInterface)
