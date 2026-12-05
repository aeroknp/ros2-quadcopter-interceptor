    cmake_minimum_required(VERSION 3.8)
    project(fawkes_estimation)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

    if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
    endif()

    # =====================================================
    # Dependencies
    # =====================================================

    find_package(ament_cmake REQUIRED)
    find_package(rclcpp REQUIRED)
    find_package(nav_msgs REQUIRED)

    find_package(fawkes_common REQUIRED)
    find_package(fawkes_msgs REQUIRED)

    # =====================================================
    # Estimator Library
    # =====================================================

    add_library(estimator SHARED
        src/estimator.cpp
    )

    target_include_directories(estimator
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
            $<INSTALL_INTERFACE:include>
    )

    ament_target_dependencies(estimator
        rclcpp
        nav_msgs
        fawkes_msgs
    )

    target_link_libraries(estimator
        fawkes_common::fawkes_common
    )

    # =====================================================
    # Estimator Node
    # =====================================================

    add_executable(estimator_node
        src/estimator_node.cpp
        src/main.cpp
    )

    target_link_libraries(estimator_node
        estimator
    )

    ament_target_dependencies(estimator_node
        rclcpp
        nav_msgs
        fawkes_msgs
    )

    # =====================================================
    # Install
    # =====================================================

    install(
        TARGETS
            estimator
            estimator_node

        EXPORT export_${PROJECT_NAME}

        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
        RUNTIME DESTINATION lib/${PROJECT_NAME}
    )

    install(
        DIRECTORY include/
        DESTINATION include
    )

    # =====================================================
    # Export
    # =====================================================

    ament_export_targets(export_${PROJECT_NAME} HAS_LIBRARY_TARGET)

    ament_package()