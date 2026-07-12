// #include "fawkes_estimation/estimator_node.hpp"

// EstimatorNode::EstimatorNode(): Node("estimator_node"){

//     imu_sub_ = this->create_subscription<sensor_msgs::msg::Imu>(
//         "/imu",
//         10,
//         std::bind(&EstimatorNode::imuCallBack,this,std::placeholders::_1)
//     );

//     gps_sub_ = this->create_subscription<sensor_msgs::msg::NavSatFix>(
//         "/gps",
//         10,
//         std::bind(&EstimatorNode::gpsCallBack,this,std::placeholders::_1)
//     );

//     state_pub_ = this->create_publisher<fawkes_msgs::msg::VehicleState>(
//         "/vehicle_state",
//         10
//     );

// }

// void EstimatorNode::imuCallBack(const sensor_msgs::msg::Imu::SharedPtr msg){

//     estimator_.updateIMU(*msg);

//     double currentTime = msg->header.stamp.sec + 1e-9 * msg->header.stamp.nanosec;

//     auto state = estimator_.estimate(currentTime);

//     state_pub_->publish(state);
// }

// void EstimatorNode::gpsCallBack(const sensor_msgs::msg::NavSatFix::SharedPtr msg){
    
//     estimator_.updateGPS(*msg);
// }

#include "fawkes_estimation/estimator_node.hpp"

EstimatorNode::EstimatorNode() : Node("estimator_node"){

    odom_sub_ = this->create_subscription<nav_msgs::msg::Odometry>(
        "/fawkes/odometry",
        10,
        std::bind(&EstimatorNode::odomCallBack, this, std::placeholders::_1)
    );

    state_pub_ = this->create_publisher<fawkes_msgs::msg::VehicleState>(
        "/vehicle_state",
        10
    );
}

void EstimatorNode::odomCallBack(const nav_msgs::msg::Odometry::SharedPtr msg){
    
    auto state = estimator_.estimate(*msg);
    state_pub_->publish(state);
}