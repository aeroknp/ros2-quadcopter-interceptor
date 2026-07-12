cmake_minimum_required(VERSION 3.8)
project(fawkes_sim)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(PkgConfig REQUIRED)
find_package(rclcpp REQUIRED)
find_package(fawkes_msgs REQUIRED)

pkg_check_modules(GZ_SIM REQUIRED gz-sim8)
pkg_check_modules(GZ_PLUGIN REQUIRED gz-plugin2)

add_library(fawkes_motor_plugin SHARED
  src/motor_plugin.cpp
)

target_include_directories(fawkes_motor_plugin PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
  ${GZ_SIM_INCLUDE_DIRS}
  ${GZ_PLUGIN_INCLUDE_DIRS}
)

target_link_directories(fawkes_motor_plugin PUBLIC
  ${GZ_SIM_LIBRARY_DIRS}
  ${GZ_PLUGIN_LIBRARY_DIRS}
)

target_link_libraries(fawkes_motor_plugin
  ${GZ_SIM_LIBRARIES}
  ${GZ_PLUGIN_LIBRARIES}
)

ament_target_dependencies(fawkes_motor_plugin
  rclcpp
  fawkes_msgs
)

install(
  TARGETS fawkes_motor_plugin
  LIBRARY DESTINATION lib
)

install(
  DIRECTORY include/
  DESTINATION include
)

ament_package()