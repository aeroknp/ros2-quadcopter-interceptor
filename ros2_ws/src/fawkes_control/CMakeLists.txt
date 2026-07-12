cmake_minimum_required(VERSION 3.8)
project(fawkes_control)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(fawkes_msgs REQUIRED)
find_package(fawkes_common REQUIRED)

# =========================
# cascade library
# =========================
add_library(cascade SHARED
  src/cascade.cpp
)

target_include_directories(cascade
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

ament_target_dependencies(cascade
  fawkes_common
  fawkes_msgs
)

target_link_libraries(cascade
  fawkes_common::fawkes_common
)

# =========================
# mixer library
# =========================
add_library(mixer SHARED
  src/mixer.cpp
)

target_include_directories(mixer
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

ament_target_dependencies(mixer
  fawkes_msgs
  fawkes_common
)

target_link_libraries(mixer
  fawkes_common::fawkes_common
)

# =========================
# controller library
# =========================
add_library(controller SHARED
  src/controller.cpp
)

target_include_directories(controller
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

ament_target_dependencies(controller
  fawkes_msgs
  fawkes_common
)

target_link_libraries(controller
  cascade
  mixer
  fawkes_common::fawkes_common
)

# =========================
# controller node
# =========================
add_executable(controller_node
  src/controller_node.cpp
  src/main.cpp
)

target_link_libraries(controller_node
  controller
)

ament_target_dependencies(controller_node
  rclcpp
  fawkes_msgs
  fawkes_common
)

install(
  TARGETS
    cascade
    mixer
    controller
    controller_node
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