// #pragma once
// #include <sensor_msgs/msg/imu.hpp>
// #include <sensor_msgs/msg/nav_sat_fix.hpp>
// #include "fawkes_msgs/msg/vehicle_state.hpp"
// #include "fawkes_common/vector3.hpp"

// class Estimator{

//     private:

//         sensor_msgs::msg::Imu latestIMU_;
//         sensor_msgs::msg::NavSatFix latestGPS_;

//         bool homeInitialised_ = false;
//         double homeLat_;
//         double homeLon_;
//         double homeAlt_;

//         double prevTime_=0.0;
//         Vector3 prevPosition_;
//         bool firstPosition_=true;

//     public:

//         Estimator();
//         void updateIMU(const sensor_msgs::msg::Imu& imu);
//         void updateGPS(const sensor_msgs::msg::NavSatFix& gps);
//         Vector3 calcVelocity(Vector3 position,double t);
//         fawkes_msgs::msg::VehicleState estimate(double currentTime);
// };

#pragma once
#include <nav_msgs/msg/odometry.hpp>
#include "fawkes_msgs/msg/vehicle_state.hpp"

class Estimator{
    public:
        Estimator();
        fawkes_msgs::msg::VehicleState estimate(const nav_msgs::msg::Odometry& odom);
};