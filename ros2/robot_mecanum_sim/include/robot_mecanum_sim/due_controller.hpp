#pragma once

#include <mutex>
#include <vector>

#include "controller_interface/controller_interface.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "rclcpp/rclcpp.hpp"
#include "robot_mecanum_sim/due_model.hpp"
#include "sensor_msgs/msg/battery_state.hpp"
#include "std_msgs/msg/float32_multi_array.hpp"

namespace robot_mecanum_sim
{

/// Arduino Due simulado como controlador ros2_control: lee posición y velocidad de las ruedas del simulador y
/// manda el par de los motores. Hacia fuera tiene los topics del Due (wheel_cmd, cmd_vel -> wheel_state,
/// odom_twist, battery_state), así que el resto del robot se lanza igual que con el Due real.
class DueController : public controller_interface::ControllerInterface
{
public:
  controller_interface::CallbackReturn on_init() override;
  controller_interface::InterfaceConfiguration command_interface_configuration() const override;
  controller_interface::InterfaceConfiguration state_interface_configuration() const override;
  controller_interface::CallbackReturn on_configure(const rclcpp_lifecycle::State &) override;
  controller_interface::CallbackReturn on_activate(const rclcpp_lifecycle::State &) override;
  controller_interface::CallbackReturn on_deactivate(const rclcpp_lifecycle::State &) override;
  controller_interface::return_type update(const rclcpp::Time & time, const rclcpp::Duration &) override;

private:
  bool readWheels(Wheels & position, Wheels & velocity) const;
  void setTorque(const Wheels & torque);
  void publish(const rclcpp::Time & time, double battery_v);

  std::vector<std::string> joints_;
  std::mutex mutex_;  // las consignas llegan por el hilo del executor
  DueModel due_;
  double now_s_ = 0.0;         // [s] de simulación, contados en pasos
  double since_step_s_ = 0.0;
  double regulator_efficiency_ = 0.9;

  rclcpp::Subscription<std_msgs::msg::Float32MultiArray>::SharedPtr wheel_cmd_sub_;
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_sub_;
  rclcpp::Publisher<std_msgs::msg::Float32MultiArray>::SharedPtr wheel_state_pub_;
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr odom_pub_;
  rclcpp::Publisher<sensor_msgs::msg::BatteryState>::SharedPtr battery_pub_;
};

}  // namespace robot_mecanum_sim
