cmake_minimum_required(VERSION 3.16)
project(robot_mecanum_sim LANGUAGES CXX)

if(CMAKE_CXX_COMPILER_ID MATCHES "(GNU|Clang)")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(controller_interface REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(hardware_interface REQUIRED)
find_package(pluginlib REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(std_msgs REQUIRED)

# El Due simulado compila el código del firmware (config.h y robot_core), no una copia.
get_filename_component(PKG_REAL_DIR ${CMAKE_CURRENT_SOURCE_DIR} REALPATH)
set(FIRMWARE_DIR ${PKG_REAL_DIR}/../../firmware/due_ros2serial)
if(NOT EXISTS ${FIRMWARE_DIR}/include/config.h)
  message(FATAL_ERROR "No está ${FIRMWARE_DIR}: este paquete necesita el repositorio robot_mecanum completo.")
endif()

add_library(${PROJECT_NAME} SHARED src/due_controller.cpp)
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_17)
target_include_directories(${PROJECT_NAME} PRIVATE
  include ${FIRMWARE_DIR}/include ${FIRMWARE_DIR}/lib/robot_core)
ament_target_dependencies(${PROJECT_NAME} PUBLIC
  controller_interface geometry_msgs hardware_interface pluginlib rclcpp rclcpp_lifecycle sensor_msgs std_msgs)

pluginlib_export_plugin_description_file(controller_interface robot_mecanum_sim.xml)

install(TARGETS ${PROJECT_NAME}
  ARCHIVE DESTINATION lib LIBRARY DESTINATION lib RUNTIME DESTINATION bin)

if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
  ament_add_gtest(test_due_model test/test_due_model.cpp)
  target_include_directories(test_due_model PRIVATE
    include ${FIRMWARE_DIR}/include ${FIRMWARE_DIR}/lib/robot_core)
endif()

ament_package()
