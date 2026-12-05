
import os

from launch import LaunchDescription
from launch.actions import ExecuteProcess, DeclareLaunchArgument, SetEnvironmentVariable
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node

from ament_index_python.packages import (
    get_package_share_directory,
    get_package_prefix
)


def generate_launch_description():

    mission = LaunchConfiguration("mission")
    target_x = LaunchConfiguration("target_x")
    target_y = LaunchConfiguration("target_y")
    target_z = LaunchConfiguration("target_z")
    target_vx = LaunchConfiguration("target_vx")
    target_vy = LaunchConfiguration("target_vy")
    target_vz = LaunchConfiguration("target_vz")

    # -------------------------
    # Resolve package paths
    # -------------------------
    bringup_share = get_package_share_directory("fawkes_bringup")
    sim_prefix = get_package_prefix("fawkes_sim")

    world_path = os.path.join(
        bringup_share,
        "worlds",
        "test_world.sdf"
    )

    model_path = os.path.join(
        bringup_share,
        "models"
    )

    plugin_path = os.path.join(
        sim_prefix,
        "lib"
    )

    return LaunchDescription([

        # -------------------------
        # Launch arguments
        # -------------------------
        DeclareLaunchArgument("mission", default_value="chase"),
        DeclareLaunchArgument("target_x", default_value="0.0"),
        DeclareLaunchArgument("target_y", default_value="3.0"),
        DeclareLaunchArgument("target_z", default_value="2.0"),
        DeclareLaunchArgument("target_vx", default_value="1.0"),
        DeclareLaunchArgument("target_vy", default_value="0.0"),
        DeclareLaunchArgument("target_vz", default_value="0.0"),

        # -------------------------
        # Gazebo environment
        # -------------------------
        SetEnvironmentVariable(
            name="GZ_SIM_RESOURCE_PATH",
            value=model_path
        ),

        SetEnvironmentVariable(
            name="GZ_SIM_SYSTEM_PLUGIN_PATH",
            value=plugin_path
        ),

        # -------------------------
        # Gazebo
        # -------------------------
        ExecuteProcess(
            cmd=["gz", "sim", world_path],
            output="screen"
        ),

        # -------------------------
        # Bridge
        # -------------------------
        Node(
            package="ros_gz_bridge",
            executable="parameter_bridge",
            name="ros_gz_bridge",
            output="screen",
            arguments=[
                "/fawkes/odometry@nav_msgs/msg/Odometry@gz.msgs.Odometry",
                "/imu@sensor_msgs/msg/Imu@gz.msgs.IMU",
                "/gps@sensor_msgs/msg/NavSatFix@gz.msgs.NavSat",
                "/world/test_world/set_pose@ros_gz_interfaces/srv/SetEntityPose",
            ]
        ),

        # -------------------------
        # Estimator
        # -------------------------
        Node(
            package="fawkes_estimation",
            executable="estimator_node",
            name="estimator_node",
            output="screen"
        ),

        # -------------------------
        # Target publisher
        # -------------------------
        Node(
            package="fawkes_target",
            executable="target_publisher",
            name="target_publisher",
            output="screen",
            parameters=[{
                "x": target_x,
                "y": target_y,
                "z": target_z,
                "vx": target_vx,
                "vy": target_vy,
                "vz": target_vz,
            }]
        ),

        # -------------------------
        # Guidance
        # -------------------------
        Node(
            package="fawkes_guidance",
            executable="guidance_node",
            name="guidance_node",
            output="screen",
            parameters=[{
                "mission_task": mission
            }]
        ),

        # -------------------------
        # Controller
        # -------------------------
        Node(
            package="fawkes_control",
            executable="controller_node",
            name="controller_node",
            output="screen"
        ),

    ])
