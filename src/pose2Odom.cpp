#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <nav_msgs/msg/odometry.hpp>

class PoseToOdomNode : public rclcpp::Node {
public:
    PoseToOdomNode() : Node("pose_to_odom_node") {
        rclcpp::QoS qos_profile(10);
        qos_profile.best_effort();
        pose_sub_ = this->create_subscription<geometry_msgs::msg::PoseStamped>(
            "/charmander/pose", qos_profile, std::bind(&PoseToOdomNode::poseCallback, this, std::placeholders::_1));
        
        odom_pub_ = this->create_publisher<nav_msgs::msg::Odometry>("/odom_robot", 10);
    }

private:
    void poseCallback(const geometry_msgs::msg::PoseStamped::SharedPtr msg) {
        auto odom_msg = nav_msgs::msg::Odometry();

        // 1. Set up the Headers and Frame IDs
        odom_msg.header.stamp = this->get_clock()->now();
        odom_msg.header.frame_id = "world";       // Parent frame
        odom_msg.child_frame_id = "robot"; // Child frame

        // 2. Wrap the incoming pose into the odometry message
        odom_msg.pose.pose = msg->pose;

        // 3. (Optional) Initialize Twist to zero, or calculate based on time derivatives
        odom_msg.twist.twist.linear.x = 0.0;
        odom_msg.twist.twist.angular.z = 0.0;

        // 4. Publish
        odom_pub_->publish(odom_msg);
    }

    rclcpp::Subscription<geometry_msgs::msg::PoseStamped>::SharedPtr pose_sub_;
    rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odom_pub_;
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<PoseToOdomNode>());
    rclcpp::shutdown();
    return 0;
}
