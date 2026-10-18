#!/usr/bin/env python3
"""
Reflex Safety Node: Edge and Pit Detection for Autonomous Bulk Storage Loader.

Continuously monitors the depth to the ground corridor immediately in front of the
tracks using the Intel RealSense depth camera. Detects sudden changes in ground
distance indicating a pit, drop-off edge, or steep hazard.

Directly publishes to:
- /safety/edge_detected (std_msgs/msg/Bool) for immediate Nav2 bypass and vehicle halt.
- /safety/ground_distance (std_msgs/msg/Float32) for telemetry and monitoring.

Compatible with ROS 2 Foxy (Ubuntu 20.04 / Python 3.8) and newer ROS 2 distros.
"""

from typing import Tuple, Optional
import rclpy
from rclpy.node import Node
from rclpy.qos import QoSProfile, ReliabilityPolicy, HistoryPolicy

from sensor_msgs.msg import Image
from std_msgs.msg import Bool, Float32, Header
from cv_bridge import CvBridge, CvBridgeError
import numpy as np
import cv2


class EdgeDetectorNode(Node):
    """
    Monitors forward ground distance and triggers reflex safety halt on edge/pit detection.
    """

    def __init__(self):
        super().__init__('edge_detector_node')

        # Parameters
        self.declare_parameter('depth_topic', '/camera/aligned_depth_to_color/image_raw')
        self.declare_parameter('edge_topic', '/safety/edge_detected')
        self.declare_parameter('distance_topic', '/safety/ground_distance')
        self.declare_parameter('debug_image_topic', '/safety/edge_debug_image')
        self.declare_parameter('publish_debug_image', True)

        # Ground corridor ROI in normalized image coordinates [0.0 - 1.0]
        self.declare_parameter('roi_x_min', 0.30)
        self.declare_parameter('roi_x_max', 0.70)
        self.declare_parameter('roi_y_min', 0.65)
        self.declare_parameter('roi_y_max', 0.90)

        # Safety thresholds (in meters)
        self.declare_parameter('nominal_ground_distance', 1.20)
        self.declare_parameter('auto_calibrate', True)
        self.declare_parameter('calibration_frames', 30)
        self.declare_parameter('pit_delta_threshold', 0.25)       # Depth increase > 25cm -> pit/drop-off
        self.declare_parameter('obstacle_delta_threshold', 0.30)  # Depth decrease > 30cm -> abrupt step
        self.declare_parameter('min_valid_ground_ratio', 0.20)    # If <20% valid returns -> cliff/void
        self.declare_parameter('consecutive_triggers', 2)

        # Read parameters
        self.depth_topic = self.get_parameter('depth_topic').get_parameter_value().string_value
        self.edge_topic = self.get_parameter('edge_topic').get_parameter_value().string_value
        self.dist_topic = self.get_parameter('distance_topic').get_parameter_value().string_value
        self.debug_topic = self.get_parameter('debug_image_topic').get_parameter_value().string_value
        self.publish_debug_image = self.get_parameter('publish_debug_image').get_parameter_value().bool_value

        self.roi_x_min = self.get_parameter('roi_x_min').get_parameter_value().double_value
        self.roi_x_max = self.get_parameter('roi_x_max').get_parameter_value().double_value
        self.roi_y_min = self.get_parameter('roi_y_min').get_parameter_value().double_value
        self.roi_y_max = self.get_parameter('roi_y_max').get_parameter_value().double_value

        self.nominal_ground_distance = self.get_parameter('nominal_ground_distance').get_parameter_value().double_value
        self.auto_calibrate = self.get_parameter('auto_calibrate').get_parameter_value().bool_value
        self.calibration_frames_target = self.get_parameter('calibration_frames').get_parameter_value().integer_value
        self.pit_threshold = self.get_parameter('pit_delta_threshold').get_parameter_value().double_value
        self.obstacle_threshold = self.get_parameter('obstacle_delta_threshold').get_parameter_value().double_value
        self.min_valid_ratio = self.get_parameter('min_valid_ground_ratio').get_parameter_value().double_value
        self.consecutive_triggers_required = self.get_parameter('consecutive_triggers').get_parameter_value().integer_value

        self.bridge = CvBridge()
        self.calibration_count = 0
        self.calibration_sum = 0.0
        self.is_calibrated = not self.auto_calibrate
        self.trigger_count = 0

        # Publishers
        self.edge_pub = self.create_publisher(Bool, self.edge_topic, 10)
        self.dist_pub = self.create_publisher(Float32, self.dist_topic, 10)

        if self.publish_debug_image:
            self.debug_pub = self.create_publisher(Image, self.debug_topic, 10)

        # Subscriber
        qos = QoSProfile(
            reliability=ReliabilityPolicy.BEST_EFFORT,
            history=HistoryPolicy.KEEP_LAST,
            depth=5
        )
        self.depth_sub = self.create_subscription(
            Image,
            self.depth_topic,
            self.depth_callback,
            qos_profile=qos
        )

        self.get_logger().info(f"EdgeDetectorNode initialized. Subscribing to: {self.depth_topic}")
        self.get_logger().info(f"Nominal ground distance: {self.nominal_ground_distance:.2f}m (auto_calibrate={self.auto_calibrate})")

    def depth_callback(self, msg: Image):
        """
        Processes depth frame to evaluate ground corridor distance.
        """
        try:
            if msg.encoding == '16UC1':
                depth_img = self.bridge.imgmsg_to_cv2(msg, desired_encoding='16UC1')
                scale = 0.001  # mm to meters
            else:
                depth_img = self.bridge.imgmsg_to_cv2(msg, desired_encoding='32FC1')
                scale = 1.0
        except CvBridgeError as e:
            self.get_logger().error(f"EdgeDetector: Failed to decode depth image: {str(e)}")
            return

        h, w = depth_img.shape[:2]

        # Extract Ground ROI in pixel coordinates
        x1 = max(0, min(int(self.roi_x_min * w), w - 1))
        x2 = max(x1 + 1, min(int(self.roi_x_max * w), w))
        y1 = max(0, min(int(self.roi_y_min * h), h - 1))
        y2 = max(y1 + 1, min(int(self.roi_y_max * h), h))

        roi = depth_img[y1:y2, x1:x2]
        total_roi_pixels = roi.size

        # Filter valid depth readings (between 0.2m and 6.0m)
        min_raw = 0.2 / scale
        max_raw = 6.0 / scale

        valid_mask = (roi > min_raw) & (roi < max_raw)
        if roi.dtype == np.float32:
            valid_mask = valid_mask & np.isfinite(roi)

        valid_pixels = roi[valid_mask]
        valid_ratio = float(valid_pixels.size) / float(total_roi_pixels) if total_roi_pixels > 0 else 0.0

        hazard_detected = False
        current_distance = self.nominal_ground_distance

        # Evaluate distance or void condition
        if valid_ratio < self.min_valid_ratio:
            # Infrared sensor failed to return sufficient ground signal (e.g. looking into a cliff or deep drop-off)
            hazard_detected = True
            current_distance = 999.0
            hazard_reason = f"Loss of ground reflection (valid ratio {valid_ratio:.2f} < {self.min_valid_ratio:.2f})"
        else:
            # Use median to avoid outliers from gravel/dust particles
            current_distance = float(np.median(valid_pixels)) * scale

            # Auto-calibration phase on flat ground during startup
            if not self.is_calibrated:
                self.calibration_sum += current_distance
                self.calibration_count += 1
                if self.calibration_count >= self.calibration_frames_target:
                    self.nominal_ground_distance = self.calibration_sum / self.calibration_count
                    self.is_calibrated = True
                    self.get_logger().info(f"Auto-calibration complete. Calibrated baseline: {self.nominal_ground_distance:.3f}m")
                return

            delta = current_distance - self.nominal_ground_distance

            if delta > self.pit_threshold:
                hazard_detected = True
                hazard_reason = f"Pit/drop detected: delta = +{delta:.2f}m (thresh {self.pit_threshold:.2f}m)"
            elif delta < -self.obstacle_threshold:
                hazard_detected = True
                hazard_reason = f"Obstacle/step detected: delta = {delta:.2f}m (thresh -{self.obstacle_threshold:.2f}m)"

        # Debouncing filter
        if hazard_detected:
            self.trigger_count += 1
        else:
            self.trigger_count = max(0, self.trigger_count - 1)

        is_confirmed_hazard = (self.trigger_count >= self.consecutive_triggers_required)

        if is_confirmed_hazard:
            self.get_logger().warn(f"REFLEX HAZARD INTERLOCK TRIGGERED: {hazard_reason}")

        # Publish reflex outputs
        edge_msg = Bool()
        edge_msg.data = bool(is_confirmed_hazard)
        self.edge_pub.publish(edge_msg)

        dist_msg = Float32()
        dist_msg.data = float(current_distance)
        self.dist_pub.publish(dist_msg)

        # Optional debug visualizer image
        if self.publish_debug_image and self.debug_pub.get_subscription_count() > 0:
            # Convert depth ROI visualization to normalized 8-bit image
            vis_depth = depth_img.astype(np.float32) * scale
            vis_depth = np.clip(vis_depth, 0.0, 4.0)
            vis_norm = cv2.normalize(vis_depth, None, 0, 255, cv2.NORM_MINMAX, dtype=cv2.CV_8U)
            vis_color = cv2.applyColorMap(vis_norm, cv2.COLORMAP_JET)

            box_color = (0, 0, 255) if is_confirmed_hazard else (0, 255, 0)
            cv2.rectangle(vis_color, (x1, y1), (x2, y2), box_color, 2)

            status_text = "HAZARD DETECTED!" if is_confirmed_hazard else "GROUND CLEAR"
            cv2.putText(vis_color, f"{status_text} | d: {current_distance:.2f}m (nom: {self.nominal_ground_distance:.2f}m)",
                        (20, 30), cv2.FONT_HERSHEY_SIMPLEX, 0.65, box_color, 2, cv2.LINE_AA)

            try:
                debug_msg = self.bridge.cv2_to_imgmsg(vis_color, encoding='bgr8')
                debug_msg.header = msg.header
                self.debug_pub.publish(debug_msg)
            except CvBridgeError as e:
                self.get_logger().warning(f"Failed to publish safety debug image: {str(e)}")


def main(args=None):
    rclpy.init(args=args)
    node = EdgeDetectorNode()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
