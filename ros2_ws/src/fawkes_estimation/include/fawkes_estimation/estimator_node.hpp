// #pragma once
// #include <rclcpp/rclcpp.hpp>
// #include "sensor_msgs/msg/imu.hpp"
// #include <sensor_msgs/msg/nav_sat_fix.hpp>
// #include "fawkes_msgs/msg/vehicle_state.hpp"
// #include "fawkes_estimation/estimator.hpp"

// class EstimatorNode : public rclcpp :: Node{

//     private:

//         void imuCallBack(const sensor_msgs::msg::Imu::SharedPtr msg);
//         void gpsCallBack(const sensor_msgs::msg::NavSatFix::SharedPtr msg);

//         Estimator estimator_;

//         rclcpp::Subscription<sensor_msgs::msg::Imu>::SharedPtr imu_sub_;
//         rclcpp::Subscription<sensor_msgs::msg::NavSatFix>::SharedPtr gps_sub_;
//         rclcpp::Publisher<fawkes_msgs::msg::VehicleState>::SharedPtr state_pub_;
        
    
//     public:
//         EstimatorNode();

// };


#pragma once
#include <rclcpp/rclcpp.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include "fawkes_msgs/msg/vehicle_state.hpp"
#include "fawkes_estimation/estimator.hpp"

class EstimatorNode : public rclcpp::Node{

    private:

        Estimator estimator_;

        rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
        rclcpp::Publisher<fawkes_msgs::msg::VehicleState>::SharedPtr state_pub_;

        void odomCallBack(const nav_msgs::msg::Odometry::SharedPtr msg);

    public:
        EstimatorNode();
};