#include "fawkes_guidance/guidance_node.hpp"

GuidanceNode::GuidanceNode() : Node("guidance_node"){

    this->declare_parameter<std::string>("mission_task","hover");
    std::string taskStr = this->get_parameter("mission_task").as_string();
    guidance_.setMissionMode(guidance_.stringToMissionMode(taskStr));

    state_sub_ = this->create_subscription<fawkes_msgs::msg::VehicleState>(
        "/vehicle_state",
        10,
        std::bind(&GuidanceNode::stateCallBack,this,std::placeholders::_1)
    );

    target_sub_ = this->create_subscription<fawkes_msgs::msg::TargetState>(
        "/target_state",
        10,
        std::bind(&GuidanceNode::targetCallBack,this,std::placeholders::_1)
    );

    guidance_pub_=this->create_publisher<fawkes_msgs::msg::GuidanceCommand>(
        "/guidance_command",
        10
    );

}

void GuidanceNode::stateCallBack(const fawkes_msgs::msg::VehicleState::SharedPtr msg){

    latestState_ = *msg;
    stateReceived_ = true;
    publishGuidance();

}

void GuidanceNode::targetCallBack(const fawkes_msgs::msg::TargetState::SharedPtr msg){

    latestTarget_ = *msg;
    targetReceived_ = true;
}

void GuidanceNode::publishGuidance(){

    if(!stateReceived_ || !targetReceived_){
        return;
    }

    auto cmd = guidance_.computeCommand(latestState_,latestTarget_);
    guidance_pub_->publish(cmd);
}