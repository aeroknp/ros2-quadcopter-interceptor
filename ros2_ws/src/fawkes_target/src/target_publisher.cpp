#include "fawkes_target/target_publisher.hpp"
#include <chrono>

using namespace std::chrono_literals;

TargetPublisher::TargetPublisher() : Node("target_publisher"){
    
    this->declare_parameter<double>("x", 0.0);
    this->declare_parameter<double>("y", 0.0);
    this->declare_parameter<double>("z", 0.0);

    this->declare_parameter<double>("vx", 0.0);
    this->declare_parameter<double>("vy", 0.0);
    this->declare_parameter<double>("vz", 0.0);

    this->declare_parameter<double>("publish_rate", 20.0);

    x_ = this->get_parameter("x").as_double();
    y_ = this->get_parameter("y").as_double();
    z_ = this->get_parameter("z").as_double();

    vx_ = this->get_parameter("vx").as_double();
    vy_ = this->get_parameter("vy").as_double();
    vz_ = this->get_parameter("vz").as_double();

    publishRate_ = this->get_parameter("publish_rate").as_double();

    targetPub_ = this->create_publisher<fawkes_msgs::msg::TargetState>(
        "/target_state",
        10
    );

    visualPub_ = this->create_publisher<geometry_msgs::msg::Pose>(
        "/model/target_marker/pose",
        10
    );

    auto period = std::chrono::duration<double>(1.0 / publishRate_);
    timer_ = this->create_wall_timer(
        std::chrono::duration_cast<std::chrono::milliseconds>(period),
        std::bind(&TargetPublisher::publishTarget, this)
    );
}

void TargetPublisher::publishTarget()
{
    fawkes_msgs::msg::TargetState targetMsg;
    geometry_msgs::msg::Pose visualMsg;

    // Fetch the values fresh on every single cycle!
    double current_x = this->get_parameter("x").as_double();
    double current_y = this->get_parameter("y").as_double();
    double current_z = this->get_parameter("z").as_double();
    
    double current_vx = this->get_parameter("vx").as_double();
    double current_vy = this->get_parameter("vy").as_double();
    double current_vz = this->get_parameter("vz").as_double();

    // Pack Internal Brains Message
    targetMsg.x = current_x;
    targetMsg.y = current_y;
    targetMsg.z = current_z;
    targetMsg.vx = current_vx;
    targetMsg.vy = current_vy;
    targetMsg.vz = current_vz;
    targetPub_->publish(targetMsg);

    // Pack Gazebo Visual Message
    visualMsg.position.x = current_x;
    visualMsg.position.y = current_y;
    visualMsg.position.z = current_z;
    visualMsg.orientation.w = 1.0; // Keep orientation stable
    visualPub_->publish(visualMsg);
}