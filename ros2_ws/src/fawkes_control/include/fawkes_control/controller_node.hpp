#pragma once
#include "rclcpp/rclcpp.hpp"
#include "fawkes_control/controller.hpp"
#include "fawkes_msgs/msg/vehicle_state.hpp"
#include "fawkes_msgs/msg/guidance_command.hpp"
#include "fawkes_msgs/msg/motor_command.hpp"

class ControllerNode : public rclcpp::Node{

    public:

        ControllerNode();

    private:

        void stateCallBack(const fawkes_msgs::msg::VehicleState::SharedPtr msg);
        void guidanceCallBack(const fawkes_msgs::msg::GuidanceCommand::SharedPtr msg);
        void publishMotorCmd();

        rclcpp::Subscription<fawkes_msgs::msg::VehicleState>::SharedPtr state_sub_;
        rclcpp::Subscription<fawkes_msgs::msg::GuidanceCommand>::SharedPtr guidance_sub_;
        rclcpp::Publisher<fawkes_msgs::msg::MotorCommand>::SharedPtr motor_cmd_pub_;

        Controller controller_;

        fawkes_msgs::msg::VehicleState latestState_;
        fawkes_msgs::msg::GuidanceCommand latestGuidance_;

        bool stateRecieved_{false};
        bool guidanceRecieved_{false};

        rclcpp::Time prevTime_;
        bool firstRun_{true};
};