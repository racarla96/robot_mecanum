#pragma once

#include <array>
#include <atomic>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "hardware_interface/handle.hpp"
#include "hardware_interface/hardware_info.hpp"
#include "hardware_interface/system_interface.hpp"
#include "hardware_interface/types/hardware_interface_return_values.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_lifecycle/state.hpp"
#include "std_msgs/msg/float32_multi_array.hpp"

namespace robot_mecanum_hardware
{

/// Hardware de ros2_control para el robot mecanum.
///
/// El Arduino Due está conectado por ros2serial (rosserial_server), así que sus datos llegan como topics:
///  - publica `wheel_cmd`   (std_msgs/Float32MultiArray): velocidad de cada rueda [rad/s], orden FL, FR, RL, RR.
///  - escucha `wheel_state` (std_msgs/Float32MultiArray): [pos x4 (rad), vel x4 (rad/s)].
/// Las juntas del URDF deben estar en el mismo orden FL, FR, RL, RR.
class RobotMecanumSystem : public hardware_interface::SystemInterface
{
public:
  RCLCPP_SHARED_PTR_DEFINITIONS(RobotMecanumSystem)

  hardware_interface::CallbackReturn on_init(const hardware_interface::HardwareInfo & info) override;
  hardware_interface::CallbackReturn on_configure(const rclcpp_lifecycle::State & previous_state) override;
  hardware_interface::CallbackReturn on_cleanup(const rclcpp_lifecycle::State & previous_state) override;
  hardware_interface::CallbackReturn on_activate(const rclcpp_lifecycle::State & previous_state) override;
  hardware_interface::CallbackReturn on_deactivate(const rclcpp_lifecycle::State & previous_state) override;

  std::vector<hardware_interface::StateInterface> export_state_interfaces() override;
  std::vector<hardware_interface::CommandInterface> export_command_interfaces() override;

  hardware_interface::return_type read(const rclcpp::Time & time, const rclcpp::Duration & period) override;
  hardware_interface::return_type write(const rclcpp::Time & time, const rclcpp::Duration & period) override;

private:
  static constexpr size_t kWheels = 4;

  void publishCommand(const std::array<double, kWheels> & cmd);
  void stopBridge();

  // Parámetros (<hardware><param> del URDF).
  std::string cmd_topic_ = "wheel_cmd";
  std::string state_topic_ = "wheel_state";
  double state_timeout_s_ = 0.5;

  // Valores expuestos a ros2_control.
  std::array<double, kWheels> hw_positions_{};
  std::array<double, kWheels> hw_velocities_{};
  std::array<double, kWheels> hw_commands_{};

  // Puente con los topics de ros2serial, en un nodo propio con su hilo.
  rclcpp::Node::SharedPtr bridge_node_;
  rclcpp::executors::SingleThreadedExecutor::SharedPtr executor_;
  std::thread executor_thread_;
  rclcpp::Publisher<std_msgs::msg::Float32MultiArray>::SharedPtr cmd_pub_;
  rclcpp::Subscription<std_msgs::msg::Float32MultiArray>::SharedPtr state_sub_;

  std::mutex state_mutex_;
  std::array<double, kWheels> rx_positions_{};
  std::array<double, kWheels> rx_velocities_{};
  rclcpp::Time last_state_time_{0, 0, RCL_STEADY_TIME};
  bool received_state_ = false;
  rclcpp::Clock steady_clock_{RCL_STEADY_TIME};
};

}  // namespace robot_mecanum_hardware
