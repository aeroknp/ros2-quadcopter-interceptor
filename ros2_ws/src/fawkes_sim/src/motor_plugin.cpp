#include "fawkes_sim/motor_plugin.hpp"

#include <iostream>
#include <functional>
#include <cmath>

#include <gz/plugin/Register.hh>
#include <gz/sim/components/Pose.hh>
#include <gz/sim/components/ExternalWorldWrenchCmd.hh>
#include <gz/msgs/wrench.pb.h>
#include <gz/math/Vector3.hh>
#include <gz/math/Pose3.hh>
#include <gz/math/Quaternion.hh>
#include <gz/sim/Util.hh> // Crucial for worldPose

namespace fawkes
{

void MotorPlugin::Configure(
    const gz::sim::Entity &_entity,
    const std::shared_ptr<const sdf::Element> &_sdf,
    gz::sim::EntityComponentManager &_ecm,
    gz::sim::EventManager &)
{
    model_ = gz::sim::Model(_entity);

    if (!model_.Valid(_ecm))
    {
        std::cerr << "[MotorPlugin] Invalid model entity\n";
        return;
    }

    baseLink_ = model_.LinkByName(_ecm, "base_link");

    if (baseLink_ == gz::sim::kNullEntity)
    {
        std::cerr << "[MotorPlugin] Could not find base_link\n";
        return;
    }

    if (_sdf && _sdf->HasElement("topic"))
    {
        topic_ = _sdf->Get<std::string>("topic");
    }

    if (_sdf && _sdf->HasElement("arm_length"))
    {
        armLength_ = _sdf->Get<double>("arm_length");
    }

    if (_sdf && _sdf->HasElement("kf"))
    {
        kf_ = _sdf->Get<double>("kf");
    }

    if (_sdf && _sdf->HasElement("km"))
    {
        km_ = _sdf->Get<double>("km");
    }

    // ROS must be initialized inside Gazebo before creating a node
    if (!rclcpp::ok())
    {
        int argc = 0;
        char **argv = nullptr;
        rclcpp::init(argc, argv);
    }

    rosNode_ = std::make_shared<rclcpp::Node>("fawkes_motor_plugin");

    motorSub_ = rosNode_->create_subscription<fawkes_msgs::msg::MotorCommand>(
        topic_,
        10,
        std::bind(&MotorPlugin::motorCallBack, this, std::placeholders::_1));

    if (!_ecm.Component<gz::sim::components::ExternalWorldWrenchCmd>(baseLink_))
    {
        _ecm.CreateComponent(
            baseLink_,
            gz::sim::components::ExternalWorldWrenchCmd());
    }

    std::cout << "[MotorPlugin] Subscribed to ROS topic: " << topic_ << "\n";
    std::cout << "[MotorPlugin] armLength = " << armLength_
              << ", kf = " << kf_
              << ", km = " << km_ << "\n";
}

void MotorPlugin::motorCallBack(const fawkes_msgs::msg::MotorCommand::SharedPtr msg)
{
    frontRPM_ = msg->front;
    rightRPM_ = msg->right;
    backRPM_  = msg->back;
    leftRPM_  = msg->left;
}

void MotorPlugin::PreUpdate(
    const gz::sim::UpdateInfo &_info,
    gz::sim::EntityComponentManager &_ecm)
{
    if (_info.paused)
    {
        return;
    }

    if (baseLink_ == gz::sim::kNullEntity)
    {
        return;
    }

    // Pull in pending ROS messages once per sim step
    if (rosNode_)
    {
        rclcpp::spin_some(rosNode_);
    }

    auto wrenchComp =
        _ecm.Component<gz::sim::components::ExternalWorldWrenchCmd>(baseLink_);

    if (!wrenchComp)
    {
        return;
    }

    const double Ff = kf_ * frontRPM_ * frontRPM_;
    const double Fr = kf_ * rightRPM_ * rightRPM_;
    const double Fb = kf_ * backRPM_  * backRPM_;
    const double Fl = kf_ * leftRPM_  * leftRPM_;

    const double Tf = km_ * frontRPM_ * frontRPM_;
    const double Tr = km_ * rightRPM_ * rightRPM_;
    const double Tb = km_ * backRPM_  * backRPM_;
    const double Tl = km_ * leftRPM_  * leftRPM_;

    const double thrust = Ff + Fr + Fb + Fl;

    // front = +y, right = +x, back = -y, left = -x
    const double tauX = armLength_ * (Ff - Fb);
    const double tauY = armLength_ * (Fl - Fr);
    const double tauZ = Tf - Tr + Tb - Tl;

    gz::math::Vector3d forceBody(0.0, 0.0, thrust);
    gz::math::Vector3d torqueBody(tauX, tauY, tauZ);

    // --- Extrating True World Pose ---
    gz::math::Pose3d worldPose = gz::sim::worldPose(baseLink_, _ecm);
    const gz::math::Quaterniond qWorldBody = worldPose.Rot();
    // ---------------------------------

    gz::math::Vector3d forceWorld  = qWorldBody.RotateVector(forceBody);
    gz::math::Vector3d torqueWorld = qWorldBody.RotateVector(torqueBody);

    gz::msgs::Wrench wrenchMsg;

    wrenchMsg.mutable_force()->set_x(forceWorld.X());
    wrenchMsg.mutable_force()->set_y(forceWorld.Y());
    wrenchMsg.mutable_force()->set_z(forceWorld.Z());

    wrenchMsg.mutable_torque()->set_x(torqueWorld.X());
    wrenchMsg.mutable_torque()->set_y(torqueWorld.Y());
    wrenchMsg.mutable_torque()->set_z(torqueWorld.Z());

    wrenchComp->SetData(wrenchMsg, [](auto &, const auto &) { return true; });
}

} // namespace fawkes

GZ_ADD_PLUGIN(
    fawkes::MotorPlugin,
    gz::sim::System,
    gz::sim::ISystemConfigure,
    gz::sim::ISystemPreUpdate
)