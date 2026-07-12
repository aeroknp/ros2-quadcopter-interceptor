#pragma once
#include "fawkes_common/vector3.hpp"
#include "fawkes_common/matrix.hpp"
#include "fawkes_common/transformations.hpp"
#include "fawkes_msgs/msg/vehicle_state.hpp"
#include "fawkes_msgs/msg/guidance_command.hpp"
#include "fawkes_msgs/msg/motor_command.hpp"
#include "fawkes_control/cascade.hpp"
#include "fawkes_control/mixer.hpp"

class Controller{

    public:

        Controller();

        fawkes_msgs::msg::MotorCommand controllerOutput(const fawkes_msgs::msg::VehicleState& state, const fawkes_msgs::msg::GuidanceCommand& guidance, double dt);

    private:

        Cascade cascade_;
        Mixer mixer_;
        
        double mass_{2.0};
        double g_{9.81};
        double dragCoeff_{0.0};

        Vector3 gravityCompensation();
        Vector3 dragCompensation(const fawkes_msgs::msg::VehicleState& state);

};
