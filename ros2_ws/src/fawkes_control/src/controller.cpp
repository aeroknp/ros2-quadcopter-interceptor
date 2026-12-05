#include "fawkes_control/controller.hpp"
#include <cmath>

Controller::Controller()
{}

fawkes_msgs::msg::MotorCommand Controller::controllerOutput(const fawkes_msgs::msg::VehicleState& state, const fawkes_msgs::msg::GuidanceCommand& guidance, double dt){

    Vector3 guidanceCmd(guidance.ax,guidance.ay,guidance.az);

    Vector3 aNetWorld = guidanceCmd + gravityCompensation() + dragCompensation(state);

    Vector3 aNetBody = globalToBody(state.phi,state.theta,state.psi)*aNetWorld;
    Vector3 aNetBodyNormalised = aNetBody.normalise();

    double aNetMag = aNetBody.magnitude();

    Vector3 errorVec(-aNetBodyNormalised[1],aNetBodyNormalised[0],0.0);

    double thrust = aNetMag*mass_;
    // double thrust = 0.0;
    Vector3 Torque = cascade_.runCascade(errorVec,state,dt);

    fawkes_msgs::msg::MotorCommand motorRPMs;

    motorRPMs = mixer_.mix(thrust,Torque);

    return motorRPMs;
}

Vector3 Controller::gravityCompensation(){

    return Vector3(0.0,0.0,g_);
}

Vector3 Controller::dragCompensation(const fawkes_msgs::msg::VehicleState& state){

    double v = std::sqrt(state.vx*state.vx + state.vy*state.vy + state.vz*state.vz);

    double fd = dragCoeff_*v*v;

    if(v!=0.0)
        return Vector3((fd/mass_)*(state.vx/v),(fd/mass_)*(state.vy/v),(fd/mass_)*(state.vz/v));
    else
        return Vector3();

}