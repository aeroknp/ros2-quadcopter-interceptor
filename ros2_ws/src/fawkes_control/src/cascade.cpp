#include "fawkes_control/cascade.hpp"
#include <algorithm>

Cascade::Cascade()
{}

Vector3 Cascade::runOuterLoop(const Vector3& errorVec){
    return kpOuter_.hadamard(errorVec);
}

Vector3 Cascade::runCascade(const Vector3& errorVec, const fawkes_msgs::msg::VehicleState& state, double dt){

    Vector3 error = runOuterLoop(errorVec) - Vector3(state.p,state.q,state.r);

    Vector3 dedt = (error - prevError_)/dt;

    errorIntegral_ = errorIntegral_ + error*dt;
    for(int i=0;i<3;i++){
        errorIntegral_[i]=std::clamp(errorIntegral_[i],-maxI[i],maxI[i]);
    }

    Vector3 torque = kpInner_.hadamard(error) + kdInner_.hadamard(dedt) + kiInner_.hadamard(errorIntegral_);

    prevError_ = error;

    return torque;
}