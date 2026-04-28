#pragma once

#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include <boost/thread/mutex.hpp>

class ScanFilter : public rclcpp::Node
{
    public:
        ScanFilter();
        void scan_callback(const sensor_msgs::msg::LaserScan::SharedPtr msg);
        void publish_filtered_scan();

    private:

        // rclcpp::Node::SharedPtr _node;

        float minAngle_ = -M_PI; // rad
        float maxAngle_ = M_PI; // rad
        float minRange_ = 0.05; // m
        float maxRange_ = 5.0; // m
        float scanRate_ = 10.0; // hz
        float offsetAngle_ = -M_PI / 2; // rad
        int desNumReadings_ = 256; // TODO
        float desired_angle_increment = 2 * M_PI / (desNumReadings_ - 1);
        std::string scanTopic_ = "/scan";

        boost::mutex scanMutex_;

        sensor_msgs::msg::LaserScan filtered_scan;

        sensor_msgs::msg::LaserScan::SharedPtr latest_scan_ptr_;
        // sensor_msgs::msg::LaserScan::SharedPtr filtered_scan_;
        rclcpp::TimerBase::SharedPtr control_timer_;
        rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr _raw_scan_sub;
        rclcpp::Publisher<sensor_msgs::msg::LaserScan>::SharedPtr _filtered_scan_pub;
};