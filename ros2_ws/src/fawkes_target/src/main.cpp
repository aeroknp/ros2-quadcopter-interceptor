#include "rclcpp/rclcpp.hpp"
#include "fawkes_target/target_publisher.hpp"

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<TargetPublisher>();

    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}