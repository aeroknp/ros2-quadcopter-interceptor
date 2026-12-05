// #include <cmath>
// #include "fawkes_common/constants.hpp"
// #include "fawkes_common/transformations.hpp"
// #include "fawkes_estimation/estimator.hpp"

// Estimator::Estimator()
// {}

// void Estimator::updateIMU(const sensor_msgs::msg::Imu& imu){

//     latestIMU_ = imu;
// }

// void Estimator::updateGPS(const sensor_msgs::msg::NavSatFix& gps){

//     latestGPS_ = gps;

//     if(homeInitialised_==false){
//         homeLat_=latestGPS_.latitude;
//         homeLon_=latestGPS_.longitude;
//         homeAlt_=latestGPS_.altitude;

//         homeInitialised_=true;
//     }
// }

// Vector3 Estimator::calcVelocity(Vector3 position,double t){

//     Vector3 velocity;

//     if(firstPosition_==true){
//         velocity = Vector3(0.0,0.0,0.0);
//         firstPosition_=false;
//     }
//     else{

//         double dt= t-prevTime_;
//         if(dt<=denMin)
//             dt=denMin;

//         velocity = (position-prevPosition_)/dt;
//     }

//     prevPosition_=position;
//     prevTime_=t;

//     return velocity;
// }

// fawkes_msgs::msg::VehicleState Estimator::estimate(double currentTime){

//     fawkes_msgs::msg::VehicleState state;

//     Vector3 eulerAngles = quaternionToEuler(latestIMU_.orientation.w,latestIMU_.orientation.x,
//                                          latestIMU_.orientation.y,latestIMU_.orientation.z);

//     state.phi=eulerAngles[0]; 
//     state.theta=eulerAngles[1]; 
//     state.psi=eulerAngles[2]; 

//     state.p=latestIMU_.angular_velocity.x;
//     state.q=latestIMU_.angular_velocity.y;
//     state.r=latestIMU_.angular_velocity.z;

//     state.ax=latestIMU_.linear_acceleration.x;
//     state.ay=latestIMU_.linear_acceleration.y;
//     state.az=latestIMU_.linear_acceleration.z;

//     if(homeInitialised_==true){
//         Vector3 position = LLAtoENU(latestGPS_.latitude,latestGPS_.longitude,latestGPS_.altitude,
//                                 homeLat_,homeLon_,homeAlt_);
    
//         state.x = position[0];                           
//         state.y = position[1];                           
//         state.z = position[2];

//         Vector3 velocity = calcVelocity(position,currentTime);

//         state.vx = velocity[0];
//         state.vy = velocity[1];
//         state.vz = velocity[2];
//     }
//     else{
//         state.x = 0.0;
//         state.y = 0.0;
//         state.z = 0.0;

//         state.vx = 0.0;
//         state.vy = 0.0;
//         state.vz = 0.0;
//     }
    

//     return state;
// }

#include "fawkes_estimation/estimator.hpp"
#include "fawkes_common/transformations.hpp"

Estimator::Estimator()
{}

fawkes_msgs::msg::VehicleState Estimator::estimate(const nav_msgs::msg::Odometry& odom){

    fawkes_msgs::msg::VehicleState state;

    state.x = odom.pose.pose.position.x;
    state.y = odom.pose.pose.position.y;
    state.z = odom.pose.pose.position.z;

    Vector3 eulerAngles = quaternionToEuler(
        odom.pose.pose.orientation.w,
        odom.pose.pose.orientation.x,
        odom.pose.pose.orientation.y,
        odom.pose.pose.orientation.z
    );

    state.phi=eulerAngles[0];
    state.theta=eulerAngles[1];
    state.psi=eulerAngles[2];

    state.p = odom.twist.twist.angular.x;
    state.q = odom.twist.twist.angular.y;
    state.r = odom.twist.twist.angular.z;

    Vector3 veloBody;

    veloBody[0]=odom.twist.twist.linear.x;
    veloBody[1]=odom.twist.twist.linear.y;
    veloBody[2]=odom.twist.twist.linear.z;

    Vector3 veloGlobal = bodyToGlobal(state.phi,state.theta,state.psi)*veloBody;
    // Vector3 veloGlobal = veloBody;

    state.vx=veloGlobal[0];
    state.vy=veloGlobal[1];
    state.vz=veloGlobal[2];

    return state;
}