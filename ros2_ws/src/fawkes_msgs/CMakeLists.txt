cmake_minimum_required(VERSION 3.8)
project(fawkes_msgs)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(builtin_interfaces REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}

  "msg/VehicleState.msg"
  "msg/MotorCommand.msg"
  "msg/GuidanceCommand.msg"
  "msg/TargetState.msg"

  DEPENDENCIES
  builtin_interfaces

)

ament_export_dependencies(rosidl_default_runtime)

ament_package()