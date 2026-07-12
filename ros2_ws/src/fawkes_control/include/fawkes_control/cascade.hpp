#pragma once
#include "fawkes_common/vector3.hpp"
#include "fawkes_msgs/msg/vehicle_state.hpp"

class Cascade{

    private:

        Vector3 kpOuter_{0.12,0.12,0.12};
        Vector3 kpInner_{2.0,2.0,2.0};
        Vector3 kdInner_{0.01,0.01,0.01};
        Vector3 kiInner_{0.02,0.02,0.02};
        Vector3 prevError_{0.0,0.0,0.0};
        Vector3 errorIntegral_{0.0,0.0,0.0};
        Vector3 maxI{0.1,0.1,0.1};

    public:

        Cascade();

        Vector3 runOuterLoop(const Vector3&);
        Vector3 runCascade(const Vector3&, const fawkes_msgs::msg::VehicleState&, double);

};