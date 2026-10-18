#!/usr/bin/env python3
"""
Synthetic RealSense D435i Camera Publisher.

Publishes aligned RGB and Depth frames (16UC1 / bgr8) to verify the perception
and reflex safety nodes offline or during automated testing.

Topics published:
- /camera/color/image_raw (sensor_msgs/Image)
- /camera/aligned_depth_to_color/image_raw (sensor_msgs/Image)
"""

import time
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import Image
from cv_bridge import CvBridge
import numpy as np
import cv2


class MockCameraPublisher(Node):
    def __init__(self):
        super().__init__('mock_camera_publisher')

        self.declare_parameter('color_topic', '/camera/color/image_raw')
        self.declare_parameter('depth_topic', '/camera/aligned_depth_to_color/image_raw')
        self.declare_parameter('rate_hz', 10.0)
        self.declare_parameter('simulate_pit', False)

        self.color_topic = self.get_parameter('color_topic').get_parameter_value().string_value
        self.depth_topic = self.get_parameter('depth_topic').get_parameter_value().string_value
        self.rate_hz = self.get_parameter('rate_hz').get_parameter_value().double_value

        self.color_pub = self.create_publisher(Image, self.color_topic, 10)
        self.depth_pub = self.create_publisher(Image, self.depth_topic, 10)

        self.bridge = CvBridge()
        self.timer = self.create_timer(1.0 / self.rate_hz, self.timer_callback)
        self.frame_count = 0

        self.get_logger().info(f"MockCameraPublisher active at {self.rate_hz} Hz.")
        self.get_logger().info(f"Publishing to: {self.color_topic} and {self.depth_topic}")

    def timer_callback(self):
        self.frame_count += 1
        now = self.get_clock().now()
        stamp = now.to_msg()
        frame_id = "camera_color_optical_frame"

        # Check if simulate_pit parameter changed
        simulate_pit = self.get_parameter('simulate_pit').get_parameter_value().bool_value

        # Generate 640x480 synthetic frame
        h, w = 480, 640
        rgb = np.zeros((h, w, 3), dtype=np.uint8)
        # Background floor (dark grey storage facility)
        rgb[:] = (45, 45, 50)

        # Draw ore pile in the center
        cv2.ellipse(rgb, (320, 260), (140, 70), 0, 0, 360, (60, 75, 110), -1)
        cv2.circle(rgb, (320, 240), 20, (80, 95, 130), -1)

        # Depth image in millimeters (16UC1)
        # Simulates ground slope: closer at bottom (1.2m = 1200mm), farther at horizon (4.0m = 4000mm)
        depth = np.zeros((h, w), dtype=np.uint16)
        y_coords = np.arange(h)[:, None]
        # Ground plane depth gradient
        ground_depth = np.clip(4000 - y_coords * 6, 800, 4500).astype(np.uint16)
        depth[:] = ground_depth

        # Ore pile region has depth ~2200mm (2.2m)
        ore_mask = np.zeros((h, w), dtype=np.uint8)
        cv2.ellipse(ore_mask, (320, 260), (140, 70), 0, 0, 360, 255, -1)
        depth[ore_mask > 0] = 2200

        # Simulate pit if requested (sudden depth increase to 2.5m in front track corridor)
        if simulate_pit or (self.frame_count % 80 >= 50):  # Intermittent pit simulation every 8 seconds
            # Track corridor: y between 0.65 and 0.90, x between 0.30 and 0.70
            y1, y2 = int(0.65 * h), int(0.90 * h)
            x1, x2 = int(0.30 * w), int(0.70 * w)
            depth[y1:y2, x1:x2] = 2500  # 2.5m (much deeper than nominal 1.2m!)

        # Convert to ROS messages with synchronized timestamp
        color_msg = self.bridge.cv2_to_imgmsg(rgb, encoding='bgr8')
        color_msg.header.stamp = stamp
        color_msg.header.frame_id = frame_id

        depth_msg = self.bridge.cv2_to_imgmsg(depth, encoding='16UC1')
        depth_msg.header.stamp = stamp
        depth_msg.header.frame_id = frame_id

        self.color_pub.publish(color_msg)
        self.depth_pub.publish(depth_msg)


def main(args=None):
    rclpy.init(args=args)
    node = MockCameraPublisher()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
