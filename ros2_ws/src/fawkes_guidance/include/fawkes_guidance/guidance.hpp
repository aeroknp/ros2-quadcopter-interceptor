#pragma once
#include <string>
#include "fawkes_common/constants.hpp"
#include "fawkes_common/vector3.hpp"
#include "fawkes_msgs/msg/vehicle_state.hpp"
#include "fawkes_msgs/msg/target_state.hpp"
#include "fawkes_msgs/msg/guidance_command.hpp"

enum class MissionMode{
    HOVER,
    LOITER,
    CHASE
};

enum class GuidanceMode{
    IDLE,
    LIFTOFF,
    HOVER,
    LOITER,
    PURE_PURSUIT,
    PROP_NAV
};

class Guidance{

    private:

        MissionMode missionMode_{MissionMode::HOVER};
        GuidanceMode currentMode_{GuidanceMode::IDLE};

        double hoverKp_{1.0};
        double hoverKd_{0.8};

        double liftoffAccel_{0.1};
        double liftoffAlt_{0.5};

        double purePursuitGain_{2.0};
        double propNavGain_{10.0};

        double chaseSwitchCosTheta_{0.5};
        double chaseSwitchSpeed_{5.0};

        fawkes_msgs::msg::GuidanceCommand idleGuidance(
            const fawkes_msgs::msg::VehicleState& state,
            const fawkes_msgs::msg::TargetState& target
        );

        fawkes_msgs::msg::GuidanceCommand liftoffGuidance(
            const fawkes_msgs::msg::VehicleState& state,
            const fawkes_msgs::msg::TargetState& target
        );

        fawkes_msgs::msg::GuidanceCommand hoverGuidance(
            const fawkes_msgs::msg::VehicleState& state,
            const fawkes_msgs::msg::TargetState& target
        );

        fawkes_msgs::msg::GuidanceCommand loiterGuidance(
            const fawkes_msgs::msg::VehicleState& state,
            const fawkes_msgs::msg::TargetState& target
        );

        fawkes_msgs::msg::GuidanceCommand purePursuitGuidance(
            const fawkes_msgs::msg::VehicleState& state,
            const fawkes_msgs::msg::TargetState& target
        );

        fawkes_msgs::msg::GuidanceCommand propNavGuidance(
            const fawkes_msgs::msg::VehicleState& state,
            const fawkes_msgs::msg::TargetState& target
        );

        void updateGuidanceMode(const fawkes_msgs::msg::VehicleState& state, const fawkes_msgs::msg::TargetState& target);
        void updateChaseMode(const fawkes_msgs::msg::VehicleState& state, const fawkes_msgs::msg::TargetState& target);

    public:

        Guidance();

        fawkes_msgs::msg::GuidanceCommand computeCommand(
            const fawkes_msgs::msg::VehicleState& state,
            const fawkes_msgs::msg::TargetState& target
        );

        MissionMode stringToMissionMode(const std::string& taskStr);
        void setMissionMode(MissionMode mode);
};