#pragma once

#include <string>
#include <rclcpp/rclcpp.hpp>
#include "fawkes_guidance/guidance.hpp"
#include "fawkes_msgs/msg/vehicle_state.hpp"
#include "fawkes_msgs/msg/target_state.hpp"
#include "fawkes_msgs/msg/guidance_command.hpp"

class GuidanceNode : public rclcpp::Node{

    public:
        
        GuidanceNode();
    
    private:

        void stateCallBack(const fawkes_msgs::msg::VehicleState::SharedPtr msg);
        void targetCallBack(const fawkes_msgs::msg::TargetState::SharedPtr msg);

        void publishGuidance();

        rclcpp::Subscription<fawkes_msgs::msg::VehicleState>::SharedPtr state_sub_;
        rclcpp::Subscription<fawkes_msgs::msg::TargetState>::SharedPtr target_sub_;
        rclcpp::Publisher<fawkes_msgs::msg::GuidanceCommand>::SharedPtr guidance_pub_;

        Guidance guidance_;

        fawkes_msgs::msg::VehicleState latestState_;
        fawkes_msgs::msg::TargetState latestTarget_;

        bool stateReceived_{false};
        bool targetReceived_{false};
              
};