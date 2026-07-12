#include "fawkes_control/controller_node.hpp"

ControllerNode::ControllerNode() : Node("controller_node"){

    state_sub_ = this->create_subscription<fawkes_msgs::msg::VehicleState>(
        "/vehicle_state",
        10,
        std::bind(&ControllerNode::stateCallBack,this,std::placeholders::_1)
    );

    guidance_sub_ = this->create_subscription<fawkes_msgs::msg::GuidanceCommand>(
        "/guidance_command",
        10,
        std::bind(&ControllerNode::guidanceCallBack,this,std::placeholders::_1)
    );

    motor_cmd_pub_ = this->create_publisher<fawkes_msgs::msg::MotorCommand>(
        "/fawkes/motor_rpm",
        10
    );

}

void ControllerNode::stateCallBack(const fawkes_msgs::msg::VehicleState::SharedPtr msg){

    latestState_ = *msg;
    stateRecieved_ = true;
    publishMotorCmd();

}

void ControllerNode::guidanceCallBack(const fawkes_msgs::msg::GuidanceCommand::SharedPtr msg){

    latestGuidance_ = *msg;
    guidanceRecieved_ = true;

}

void ControllerNode::publishMotorCmd(){

    if(!stateRecieved_ || !guidanceRecieved_){
        return;
    }

    rclcpp::Time currentTime_ = this->now();

    if(firstRun_){
        prevTime_ = this->now();
        firstRun_ = false;
    }

    double dt = (currentTime_ - prevTime_).seconds();

    if(dt<=1e-6){
        dt=0.01;
    }

    prevTime_ = currentTime_;

    auto motorCmd = controller_.controllerOutput(latestState_,latestGuidance_,dt);
    motor_cmd_pub_->publish(motorCmd);

}