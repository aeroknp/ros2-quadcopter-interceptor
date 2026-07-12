cmake_minimum_required(VERSION 3.8)
project(fawkes_guidance)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(fawkes_msgs REQUIRED)
find_package(fawkes_common REQUIRED)

add_library(guidance SHARED
  src/guidance.cpp
)

target_include_directories(guidance
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

ament_target_dependencies(guidance
  rclcpp
  fawkes_msgs
  fawkes_common
)

target_link_libraries(guidance
  fawkes_common::fawkes_common
)

add_executable(guidance_node
  src/guidance_node.cpp
  src/main.cpp
)

target_link_libraries(guidance_node
  guidance
)

ament_target_dependencies(guidance_node
  rclcpp
  fawkes_msgs
  fawkes_common
)

install(
  TARGETS
    guidance
    guidance_node
  EXPORT export_${PROJECT_NAME}
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION lib/${PROJECT_NAME}
)

install(
  DIRECTORY include/
  DESTINATION include
)

ament_export_targets(export_${PROJECT_NAME} HAS_LIBRARY_TARGET)

ament_package()