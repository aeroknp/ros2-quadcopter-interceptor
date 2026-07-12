#pragma once
#include "fawkes_common/vector3.hpp"
#include "fawkes_msgs/msg/motor_command.hpp"

class Mixer{

    private:

        double armLength_{0.2};
        double kf_{2.5e-7};
        double km_{5.0e-9};
        double maxRPM_{8000.0};

    public:

        Mixer();

        fawkes_msgs::msg::MotorCommand mix(double thurst, const Vector3& torque);

};