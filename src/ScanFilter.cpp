#include <ldrobot_filter/ScanFilter.h>

ScanFilter::ScanFilter() : Node("scan_filter_node")
{
    _raw_scan_sub = this->create_subscription<sensor_msgs::msg::LaserScan>(
        "/scan", 10, std::bind(&ScanFilter::scan_callback, this, std::placeholders::_1));

    _filtered_scan_pub = this->create_publisher<sensor_msgs::msg::LaserScan>("/filtered_scan", 10);

    // --- Control loop timer ---
    control_timer_ = this->create_wall_timer(
        std::chrono::duration<double>(1.0 / scanRate_),
        std::bind(&ScanFilter::publish_filtered_scan, this));

    filtered_scan.header.frame_id = "rplidar_link_rotated";
    filtered_scan.angle_min = minAngle_;
    filtered_scan.angle_max = maxAngle_;
    filtered_scan.range_min = minRange_;
    filtered_scan.range_max = maxRange_;
    filtered_scan.angle_increment = desired_angle_increment;
    filtered_scan.ranges.resize(desNumReadings_, std::numeric_limits<float>::infinity());
}

void ScanFilter::scan_callback(const sensor_msgs::msg::LaserScan::SharedPtr msg)
{
    boost::mutex::scoped_lock gapset(scanMutex_);

    // RCLCPP_INFO(this->get_logger(), "Received scan with %d readings", msg->ranges.size());

    latest_scan_ptr_ = msg;
}

void ScanFilter::publish_filtered_scan()
{
    boost::mutex::scoped_lock gapset(scanMutex_);

    if (latest_scan_ptr_ == nullptr) 
    {
        RCLCPP_WARN(this->get_logger(), "No scan received yet, skipping publish");
        return;
    }

    sensor_msgs::msg::LaserScan latest_scan = *latest_scan_ptr_; // copy the latest scan

    filtered_scan.header = latest_scan.header;
    filtered_scan.header.frame_id = "rplidar_link_rotated";
    filtered_scan.time_increment = latest_scan.time_increment;
    filtered_scan.scan_time = latest_scan.scan_time;

    // TODOD
    // Downsample size from N to 512
    for (size_t i = 0; i < latest_scan.ranges.size(); i++)
    {
        // original scan point
        float range = latest_scan.ranges[i];

        if (std::isinf(range) || std::isnan(range)) 
        {
            continue; // skip invalid readings
        }

        float original_angle = latest_scan.angle_min + i * latest_scan.angle_increment;

        // RCLCPP_INFO_STREAM(this->get_logger(), "Original scan angle min: " << latest_scan.angle_min);
        // RCLCPP_INFO_STREAM(this->get_logger(), "Original scan angle max: " << latest_scan.angle_max);
        // RCLCPP_INFO_STREAM(this->get_logger(), "Original scan num readings: " << latest_scan.ranges.size());
        // RCLCPP_INFO_STREAM(this->get_logger(), "Original scan angle increment: " << latest_scan.angle_increment);

        // RCLCPP_INFO_STREAM(this->get_logger(), "Original scan point [" << i << "], (theta: " << original_angle << ", range: " << range << ")");
        
        // Offset angle to be wrt rotated frame
        float offset_angle = original_angle + offsetAngle_;

        // Re-map to [-pi, pi]
        while (offset_angle > maxAngle_) 
        {
            offset_angle -= 2 * M_PI;
        } 
        
        while (offset_angle < minAngle_) 
        {
            offset_angle += 2 * M_PI;
        }

        // RCLCPP_INFO_STREAM(this->get_logger(), "Offset scan point [" << i << "], (theta: " << offset_angle << ", range: " << range << ")");

        float offset_index = (offset_angle - minAngle_) / desired_angle_increment;

        // RCLCPP_INFO_STREAM(this->get_logger(), "Offset index for scan point [" << i << "]: " << offset_index);

        int offset_index_int = static_cast<int>(std::round(offset_index));

        // RCLCPP_INFO_STREAM(this->get_logger(), "Offset index (integer) for scan point [" << i << "]: " << offset_index_int);

        // if (offset_index_int <= 0 || offset_index_int >= desNumReadings_)
        // {
        //     RCLCPP_WARN(this->get_logger(), "Offset index out of bounds: %d", offset_index_int);
        //     // continue;
        // }

        float clipped_range = std::min(maxRange_, std::max(minRange_, range));

        // RCLCPP_INFO_STREAM(this->get_logger(), "Clipped range for scan point [" << i << "]: " << clipped_range);

        filtered_scan.ranges[offset_index_int] = clipped_range;
    }

    _filtered_scan_pub->publish(filtered_scan);
}