#include <gtest/gtest.h>

#include <string>

#include "hardware_interface/resource_manager.hpp"
#include "rclcpp/rclcpp.hpp"

TEST(TestRobotMecanumSystem, load_plugin)
{
  const std::string urdf = R"(
  <ros2_control name="RobotMecanum" type="system">
    <hardware>
      <plugin>robot_mecanum_hardware/RobotMecanumSystem</plugin>
      <param name="state_timeout">0.5</param>
    </hardware>
    <joint name="fl_wheel_joint"><command_interface name="velocity"/><state_interface name="position"/><state_interface name="velocity"/></joint>
    <joint name="fr_wheel_joint"><command_interface name="velocity"/><state_interface name="position"/><state_interface name="velocity"/></joint>
    <joint name="rl_wheel_joint"><command_interface name="velocity"/><state_interface name="position"/><state_interface name="velocity"/></joint>
    <joint name="rr_wheel_joint"><command_interface name="velocity"/><state_interface name="position"/><state_interface name="velocity"/></joint>
  </ros2_control>)";
  auto node = std::make_shared<rclcpp::Node>("test_node");
  std::string links = R"(<robot name="robot_mecanum"><link name="base_link"/>)";
  for (const char * w : {"fl", "fr", "rl", "rr"}) {
    links += std::string("<link name=\"") + w + "_wheel_link\"/><joint name=\"" + w +
      "_wheel_joint\" type=\"continuous\"><parent link=\"base_link\"/><child link=\"" + w +
      "_wheel_link\"/><axis xyz=\"0 1 0\"/></joint>";
  }
  const auto full = links + urdf + "</robot>";
  ASSERT_NO_THROW(hardware_interface::ResourceManager rm(full, node->get_node_clock_interface(),
    node->get_node_logging_interface()));
}

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  ::testing::InitGoogleTest(&argc, argv);
  int r = RUN_ALL_TESTS();
  rclcpp::shutdown();
  return r;
}
