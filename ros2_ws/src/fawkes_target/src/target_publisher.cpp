#include "fawkes_target/target_publisher.hpp"
#include <chrono>

using namespace std::chrono_literals;

TargetPublisher::TargetPublisher() : Node("target_publisher"){
    
    // Initial states loaded from parameters
    this->declare_parameter<double>("x", 10.0); // Offset X so it oscillates
    this->declare_parameter<double>("y", 0.0);
    this->declare_parameter<double>("z", 5.0);

    this->declare_parameter<double>("vx", 0.0);
    this->declare_parameter<double>("vy", 0.0); // Give it vy so it orbits
    this->declare_parameter<double>("vz", 0.0);

    this->declare_parameter<double>("publish_rate", 20.0);

    x_ = this->get_parameter("x").as_double();
    y_ = this->get_parameter("y").as_double();
    z_ = this->get_parameter("z").as_double();

    vx_ = this->get_parameter("vx").as_double();
    vy_ = this->get_parameter("vy").as_double();
    vz_ = this->get_parameter("vz").as_double();

    publishRate_ = this->get_parameter("publish_rate").as_double();

    // Initialize time for integration
    prevTime_ = this->now();

    targetPub_ = this->create_publisher<fawkes_msgs::msg::TargetState>(
        "/target_state",
        10
    );

    poseClient_ = this->create_client<ros_gz_interfaces::srv::SetEntityPose>(
        "/world/test_world/set_pose"
    );

    auto period = std::chrono::duration<double>(1.0 / publishRate_);
    timer_ = this->create_wall_timer(
        std::chrono::duration_cast<std::chrono::nanoseconds>(period),
        std::bind(&TargetPublisher::publishTarget, this)
    );
}

void TargetPublisher::publishTarget(){
    
    // 1. Calculate real dynamic dt
    rclcpp::Time currentTime = this->now();

    // 1. First-Run Safety Catch
    if (firstRun_) {
        prevTime_ = currentTime;
        firstRun_ = false;
        return; // Skip the math on the first tick so dt doesn't explode
    }

    // 2. Calculate real dynamic dt
    double dt = (currentTime - prevTime_).seconds();
    
    // Safety clamp for dt in case simulation pauses
    if(dt > 0.1 || dt <= 0.0){
        dt = 1.0 / publishRate_;
    }
    prevTime_ = currentTime;

    // 2. The Target Derivatives Math
    double omega = 0.2;

    double dxdt = vx_;
    double dydt = vy_;
    double dzdt = vz_;

    // double dvxdt = 0.0;
    // double dvydt = 0.0;
    // double dvzdt = 0.0; 

    double dvxdt = -(omega * omega) * x_;
    // double dvydt = -(omega * omega) * y_;
    double dvydt = 0.0;
    double dvzdt = 0.0; 
    // double dvzdt = -(omega * omega) * (z_ - 10.0); // Uncomment for Z-axis oscillation

    // 3. Forward Euler Integration
    x_ += dxdt * dt;
    y_ += dydt * dt;
    z_ += dzdt * dt;

    vx_ += dvxdt * dt;
    vy_ += dvydt * dt;
    vz_ += dvzdt * dt;

    // 4. Pack Internal Brains Message
    fawkes_msgs::msg::TargetState targetMsg;
    targetMsg.x = x_;
    targetMsg.y = y_;
    targetMsg.z = z_;
    targetMsg.vx = vx_;
    targetMsg.vy = vy_;
    targetMsg.vz = vz_;
    targetPub_->publish(targetMsg);

    // 5. Pack Gazebo Set-Pose Request
    if (poseClient_->service_is_ready())
    {
        auto request = std::make_shared<ros_gz_interfaces::srv::SetEntityPose::Request>();
        request->entity.name = "target_marker";
        request->entity.type = ros_gz_interfaces::msg::Entity::MODEL;

        request->pose.position.x = x_;
        request->pose.position.y = y_;
        request->pose.position.z = z_;
        request->pose.orientation.w = 1.0; 

        poseClient_->async_send_request(request);
    }
}