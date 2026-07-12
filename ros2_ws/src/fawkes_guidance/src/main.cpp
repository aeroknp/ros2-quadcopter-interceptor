#include "rclcpp/rclcpp.hpp"
#include "fawkes_guidance/guidance_node.hpp"

int main(int argc,char** argv){

    rclcpp::init(argc,argv);

    auto node = std::make_shared<GuidanceNode>();

    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}