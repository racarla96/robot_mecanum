cmake_minimum_required(VERSION 3.20)
project(robot_mecanum_easynav LANGUAGES CXX)

if(CMAKE_CXX_COMPILER_ID MATCHES "(GNU|Clang)")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(easynav_common REQUIRED)
find_package(easynav_core REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(pluginlib REQUIRED)
find_package(rclcpp REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)

add_library(${PROJECT_NAME} SHARED src/tf_localizer.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE
  easynav_common::easynav_common
  easynav_core::easynav_core
  pluginlib::pluginlib
  rclcpp::rclcpp
  tf2::tf2
  ${geometry_msgs_TARGETS}
  ${nav_msgs_TARGETS}
  ${tf2_geometry_msgs_TARGETS}
)

pluginlib_export_plugin_description_file(easynav_core robot_mecanum_easynav.xml)

install(TARGETS ${PROJECT_NAME}
  ARCHIVE DESTINATION lib LIBRARY DESTINATION lib RUNTIME DESTINATION bin)

ament_package()
