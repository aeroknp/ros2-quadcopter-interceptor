#include "fawkes_guidance/guidance.hpp"
#include <algorithm>
#include <cmath>

Guidance::Guidance()
{}

MissionMode Guidance::stringToMissionMode(const std::string& taskStr){

    if(taskStr == "hover"){
        return MissionMode::HOVER;
    }
    else if(taskStr == "loiter"){
        return MissionMode::LOITER;
    }
    else if(taskStr == "chase"){
        return MissionMode::CHASE;
    }
    else{
        return MissionMode::HOVER;
    }
}

void Guidance::setMissionMode(MissionMode mode){
    missionMode_ = mode;
}

void Guidance::updateGuidanceMode(const fawkes_msgs::msg::VehicleState& state,const fawkes_msgs::msg::TargetState& target){

    switch (currentMode_)
    {
        case GuidanceMode::IDLE:{
            currentMode_=GuidanceMode::LIFTOFF;
            break;
        }
        case GuidanceMode::LIFTOFF:{

            if(state.z>=liftoffAlt_){

                switch (missionMode_)
                {
                    case MissionMode::HOVER:{
                        currentMode_=GuidanceMode::HOVER;
                        break;
                    }
                    case MissionMode::LOITER:{
                        currentMode_=GuidanceMode::LOITER;
                        break;
                    }
                    case MissionMode::CHASE:{
                        currentMode_=GuidanceMode::PURE_PURSUIT;
                        break;
                    }
                }
            }    
            break;
        }
        case GuidanceMode::HOVER:{
            break;
        }
        case GuidanceMode::LOITER:{
            break;
        }
        case GuidanceMode::PURE_PURSUIT:{
            updateChaseMode(state,target);
            break;
        }
        case GuidanceMode::PROP_NAV:{
            break;
        }
    }
}

void Guidance::updateChaseMode(const fawkes_msgs::msg::VehicleState& state, const fawkes_msgs::msg::TargetState& target){

    Vector3 rT(target.x,target.y,target.z);
    Vector3 rM(state.x,state.y,state.z);
    Vector3 vM(state.vx,state.vy,state.vz);
    Vector3 rTM = rT - rM;

    double cosTheta = (vM*rTM)/std::max(vM.magnitude()*rTM.magnitude(),1e-6);

    if(cosTheta>chaseSwitchCosTheta_){
        if(vM.magnitude()>chaseSwitchSpeed_){
            currentMode_=GuidanceMode::PROP_NAV;
        }
        else{
            currentMode_=GuidanceMode::PURE_PURSUIT;
        }
    }
    else{
        currentMode_=GuidanceMode::PURE_PURSUIT;
    }
}

fawkes_msgs::msg::GuidanceCommand Guidance::computeCommand(const fawkes_msgs::msg::VehicleState& state,const fawkes_msgs::msg::TargetState& target){

    updateGuidanceMode(state,target);
    switch (currentMode_)
    {
        case GuidanceMode::LIFTOFF:
            return liftoffGuidance(state,target);

        case GuidanceMode::HOVER:
            return hoverGuidance(state,target);

        case GuidanceMode::LOITER:
            return loiterGuidance(state,target);

        case GuidanceMode::PURE_PURSUIT:
            return purePursuitGuidance(state,target);

        case GuidanceMode::PROP_NAV:
            return propNavGuidance(state,target);

        case GuidanceMode::IDLE:
            return idleGuidance(state,target);
    }
    return fawkes_msgs::msg::GuidanceCommand();
}

fawkes_msgs::msg::GuidanceCommand Guidance::idleGuidance(
    const fawkes_msgs::msg::VehicleState& state, 
    const fawkes_msgs::msg::TargetState& target
){

    fawkes_msgs::msg::GuidanceCommand cmd;

    cmd.ax=0.0;
    cmd.ay=0.0;
    cmd.az=0.0;

    return cmd;

}

fawkes_msgs::msg::GuidanceCommand Guidance::liftoffGuidance(
    const fawkes_msgs::msg::VehicleState& state,
    const fawkes_msgs::msg::TargetState& target
){

    fawkes_msgs::msg::GuidanceCommand cmd;

    cmd.ax=0.0;
    cmd.ay=0.0;
    cmd.az=liftoffAccel_;

    return cmd;
}

fawkes_msgs::msg::GuidanceCommand Guidance::hoverGuidance(
    const fawkes_msgs::msg::VehicleState& state,
    const fawkes_msgs::msg::TargetState& target
){

    fawkes_msgs::msg::GuidanceCommand cmd;

    cmd.ax = hoverKp_*(target.x - state.x) + hoverKd_*(target.vx - state.vx);
    cmd.ay = hoverKp_*(target.y - state.y) + hoverKd_*(target.vy - state.vy);
    cmd.az = hoverKp_*(target.z - state.z) + hoverKd_*(target.vz - state.vz);

    return cmd;
}

fawkes_msgs::msg::GuidanceCommand Guidance::loiterGuidance(
    const fawkes_msgs::msg::VehicleState& state,
    const fawkes_msgs::msg::TargetState& target
){

    fawkes_msgs::msg::GuidanceCommand cmd;

    cmd.ax=0.0;
    cmd.ay=0.0;
    cmd.az=0.0;

    return cmd;
}

fawkes_msgs::msg::GuidanceCommand Guidance::purePursuitGuidance(
    const fawkes_msgs::msg::VehicleState& state,
    const fawkes_msgs::msg::TargetState& target
){
    
    Vector3 rT(target.x,target.y,target.z);
    Vector3 rM(state.x,state.y,state.z);       

    Vector3 rTMhat = (rT - rM).normalise();

    fawkes_msgs::msg::GuidanceCommand cmd;

    cmd.ax= purePursuitGain_*rTMhat[0];
    cmd.ay= purePursuitGain_*rTMhat[1];
    cmd.az= purePursuitGain_*rTMhat[2];

    return cmd;
}

fawkes_msgs::msg::GuidanceCommand Guidance::propNavGuidance(
    const fawkes_msgs::msg::VehicleState& state,
    const fawkes_msgs::msg::TargetState& target
){

    Vector3 rT(target.x,target.y,target.z);
    Vector3 vT(target.vx,target.vy,target.vz);
    Vector3 rM(state.x,state.y,state.z);
    Vector3 vM(state.vx,state.vy,state.vz);

    Vector3 rTM = rT - rM;
    Vector3 vTM = vT - vM;

    Vector3 LOS(atan2(rTM[1],rTM[0]),atan2(rTM[2],rTM[0]),atan2(rTM[2],rTM[1]));

    // Getting lamda dot xy, xz and yz in this order
    Vector3 LOSDot(
        ((rTM[0]*vTM[1]-rTM[1]*vTM[0])/std::max(rTM[0]*rTM[0]+rTM[1]*rTM[1],denMin)),
        ((rTM[0]*vTM[2]-rTM[2]*vTM[0])/std::max(rTM[0]*rTM[0]+rTM[2]*rTM[2],denMin)),
        ((rTM[1]*vTM[2]-rTM[2]*vTM[1])/std::max(rTM[1]*rTM[1]+rTM[2]*rTM[2],denMin))
    );

    // Getting the closing velocity in xy, xz and yz planes
    Vector3 vC(
        (-(rTM[0]*vTM[0]+rTM[1]*vTM[1])/std::max(std::sqrt(rTM[0]*rTM[0]+rTM[1]*rTM[1]),denMin)),
        (-(rTM[0]*vTM[0]+rTM[2]*vTM[2])/std::max(std::sqrt(rTM[0]*rTM[0]+rTM[2]*rTM[2]),denMin)),
        (-(rTM[1]*vTM[1]+rTM[2]*vTM[2])/std::max(std::sqrt(rTM[1]*rTM[1]+rTM[2]*rTM[2]),denMin))
    );

    // Getting the command accelerations for xy, xz and yz planes
    Vector3 nC(
        propNavGain_*vC[0]*LOSDot[0],
        propNavGain_*vC[1]*LOSDot[1],
        propNavGain_*vC[2]*LOSDot[2]
    );

    fawkes_msgs::msg::GuidanceCommand cmd;

    cmd.ax= - nC[0]*sin(LOS[0]) - nC[1]*sin(LOS[1]);
    cmd.ay= nC[0]*cos(LOS[0]) - nC[2]*sin(LOS[2]);
    cmd.az= nC[1]*cos(LOS[1]) + nC[2]*cos(LOS[2]);

    return cmd;
}