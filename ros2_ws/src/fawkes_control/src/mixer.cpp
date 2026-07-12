#include "fawkes_control/mixer.hpp"
#include <array>
#include <cmath>
#include <algorithm>

Mixer::Mixer()
{}

fawkes_msgs::msg::MotorCommand Mixer::mix(double thrust, const Vector3& torque){

    double c = km_/kf_;
    double d = armLength_;

    std::array<double,4> forces = {
                    0.25*thrust + (torque[0])/(2*d) + (torque[2]/(4*c)),
                    0.25*thrust - (torque[1])/(2*d) - (torque[2]/(4*c)),
                    0.25*thrust - (torque[0])/(2*d) + (torque[2]/(4*c)),
                    0.25*thrust + (torque[1])/(2*d) - (torque[2]/(4*c))
    };

    double minforce=*std::min_element(forces.begin(),forces.end());
    if(minforce<0.0){
        for(int i=0;i<4;i++)
            forces[i]-=minforce;
    }

    std::array<double,4> RPMs;
    for(int i=0;i<4;i++)
        RPMs[i]=sqrt(forces[i]/kf_);

    // Clamping the RPMs to the maximum RPM while maintaining balance
    double maxRPM=*std::max_element(RPMs.begin(),RPMs.end());
    if(maxRPM>maxRPM_){
        double sf=maxRPM/maxRPM_;
        for(int i=0;i<4;i++)
            RPMs[i]/=sf;
    }

    fawkes_msgs::msg::MotorCommand cmd;

    cmd.front=RPMs[0];
    cmd.right=RPMs[1];
    cmd.back=RPMs[2];
    cmd.left=RPMs[3];

    return cmd;
}