#pragma once
#include "rclcpp/rclcpp.hpp"
#include "ros_gz_interfaces/srv/set_entity_pose.hpp"
#include "fawkes_msgs/msg/target_state.hpp"

class TargetPublisher : public rclcpp::Node{

    public:

        TargetPublisher();

    private:

        void publishTarget();

        rclcpp::Publisher<fawkes_msgs::msg::TargetState>::SharedPtr targetPub_;
        rclcpp::Client<ros_gz_interfaces::srv::SetEntityPose>::SharedPtr poseClient_;
        rclcpp::TimerBase::SharedPtr timer_;

        double x_{0.0};
        double y_{0.0};
        double z_{2.0};

        double vx_{0.0};
        double vy_{0.0};
        double vz_{0.0};

        double publishRate_{20.0};

        // Time tracking variables
        rclcpp::Time prevTime_;
        bool firstRun_{true}; 
};