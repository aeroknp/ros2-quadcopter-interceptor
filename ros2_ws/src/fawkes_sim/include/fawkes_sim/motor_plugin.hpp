#pragma once

#include <memory>
#include <string>

#include <rclcpp/rclcpp.hpp>
#include "fawkes_msgs/msg/motor_command.hpp"

#include <gz/sim/System.hh>
#include <gz/sim/Model.hh>
#include <gz/sim/Entity.hh>
#include <gz/sim/EntityComponentManager.hh>
#include <gz/sim/EventManager.hh>
#include <sdf/Element.hh>

namespace fawkes
{

class MotorPlugin
    : public gz::sim::System,
      public gz::sim::ISystemConfigure,
      public gz::sim::ISystemPreUpdate
{
public:
    void Configure(
        const gz::sim::Entity &_entity,
        const std::shared_ptr<const sdf::Element> &_sdf,
        gz::sim::EntityComponentManager &_ecm,
        gz::sim::EventManager &_eventMgr) override;

    void PreUpdate(
        const gz::sim::UpdateInfo &_info,
        gz::sim::EntityComponentManager &_ecm) override;

private:
    void motorCallBack(const fawkes_msgs::msg::MotorCommand::SharedPtr msg);

private:
    gz::sim::Model model_{gz::sim::kNullEntity};
    gz::sim::Entity baseLink_{gz::sim::kNullEntity};

    std::shared_ptr<rclcpp::Node> rosNode_;
    rclcpp::Subscription<fawkes_msgs::msg::MotorCommand>::SharedPtr motorSub_;

    std::string topic_{"/fawkes/motor_rpm"};

    double armLength_{0.20};
    double kf_{2.5e-7};
    double km_{5.0e-9};

    double frontRPM_{0.0};
    double rightRPM_{0.0};
    double backRPM_{0.0};
    double leftRPM_{0.0};
};

} // namespace fawkes