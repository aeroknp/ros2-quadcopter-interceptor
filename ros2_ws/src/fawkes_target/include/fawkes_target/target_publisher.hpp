#pragma once
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/pose.hpp"
#include "fawkes_msgs/msg/target_state.hpp"

class TargetPublisher : public rclcpp::Node{

    public:

        TargetPublisher();

    private:

        void publishTarget();

        rclcpp::Publisher<fawkes_msgs::msg::TargetState>::SharedPtr targetPub_;
        rclcpp::Publisher<geometry_msgs::msg::Pose>::SharedPtr visualPub_;
        rclcpp::TimerBase::SharedPtr timer_;

        double x_{0.0};
        double y_{0.0};
        double z_{2.0};

        double vx_{0.0};
        double vy_{0.0};
        double vz_{0.0};

        double publishRate_{20.0};
};