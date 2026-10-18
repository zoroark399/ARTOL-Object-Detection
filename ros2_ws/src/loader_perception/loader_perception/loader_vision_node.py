#!/usr/bin/env python3
"""
ROS 2 Perception Node for Autonomous Bulk Storage Loader.

Executes the sequential 6-step perception pipeline:
1. Capture (Synchronized RGB-D from Intel RealSense D435i)
2. Preprocess (Letterbox & Normalization for YOLOv8n)
3. Inference (NVIDIA Jetson Xavier NX GPU with TensorRT 8.x)
4. Filter (NMS & Confidence Thresholding)
5. Depth Association (GPU-accelerated average depth across detection bounding box)
6. Publish (loader_interfaces/msg/TargetDetectionArray to /perception/detections)

Compatible with ROS 2 Foxy (Ubuntu 20.04 / Python 3.8) and newer ROS 2 distros.
"""

from typing import List, Tuple, Dict, Optional
import rclpy
from rclpy.node import Node
from rclpy.qos import QoSProfile, ReliabilityPolicy, HistoryPolicy

from sensor_msgs.msg import Image
from std_msgs.msg import Header
from cv_bridge import CvBridge, CvBridgeError
import message_filters
import cv2
import numpy as np

from loader_interfaces.msg import TargetDetection, TargetDetectionArray
from loader_perception.trt_inference import YOLOv8TRTRunner
from loader_perception.gpu_depth_averaging import GPUDepthAverager


class LoaderVisionNode(Node):
    """
    Core ROS 2 node executing YOLOv8n detection and GPU-accelerated depth association.
    """

    def __init__(self):
        super().__init__('loader_vision_node')

        # Declare ROS 2 Parameters with sensible industrial defaults
        self.declare_parameter('color_topic', '/camera/color/image_raw')
        self.declare_parameter('depth_topic', '/camera/aligned_depth_to_color/image_raw')
        self.declare_parameter('detections_topic', '/perception/detections')
        self.declare_parameter('debug_image_topic', '/perception/debug_image')
        self.declare_parameter('engine_path', '/home/ongasp/models/yolov8n.engine')
        self.declare_parameter('conf_threshold', 0.60)
        self.declare_parameter('iou_threshold', 0.45)
        self.declare_parameter('use_gpu_depth', True)
        self.declare_parameter('sync_queue_size', 10)
        self.declare_parameter('sync_slop', 0.05)
        self.declare_parameter('publish_debug_image', True)

        # Retrieve parameters
        self.color_topic = self.get_parameter('color_topic').get_parameter_value().string_value
        self.depth_topic = self.get_parameter('depth_topic').get_parameter_value().string_value
        self.detections_topic = self.get_parameter('detections_topic').get_parameter_value().string_value
        self.debug_image_topic = self.get_parameter('debug_image_topic').get_parameter_value().string_value
        self.engine_path = self.get_parameter('engine_path').get_parameter_value().string_value
        self.conf_thresh = self.get_parameter('conf_threshold').get_parameter_value().double_value
        self.iou_thresh = self.get_parameter('iou_threshold').get_parameter_value().double_value
        self.use_gpu_depth = self.get_parameter('use_gpu_depth').get_parameter_value().bool_value
        self.sync_queue_size = self.get_parameter('sync_queue_size').get_parameter_value().integer_value
        self.sync_slop = self.get_parameter('sync_slop').get_parameter_value().double_value
        self.publish_debug_image = self.get_parameter('publish_debug_image').get_parameter_value().bool_value

        self.get_logger().info("Initializing LoaderVisionNode with:")
        self.get_logger().info(f"  Color topic: {self.color_topic}")
        self.get_logger().info(f"  Depth topic: {self.depth_topic}")
        self.get_logger().info(f"  Engine path: {self.engine_path}")
        self.get_logger().info(f"  Confidence threshold: {self.conf_thresh}")

        # Initialize CV Bridge
        self.bridge = CvBridge()

        # Initialize TensorRT Runner
        self.trt_runner = YOLOv8TRTRunner(
            engine_path=self.engine_path,
            input_size=(640, 640),
            conf_thresh=self.conf_thresh,
            iou_thresh=self.iou_thresh,
            class_names={0: "ore_pile", 1: "hopper_intake", 2: "hazard"}
        )

        # Initialize GPU Depth Averager (CuPy / CUDA with vectorized fallback)
        self.depth_averager = GPUDepthAverager(
            min_valid_depth=0.2,
            max_valid_depth=15.0,
            use_gpu=self.use_gpu_depth
        )

        # Publishers
        self.detections_pub = self.create_publisher(
            TargetDetectionArray,
            self.detections_topic,
            10
        )

        if self.publish_debug_image:
            self.debug_pub = self.create_publisher(
                Image,
                self.debug_image_topic,
                10
            )

        # Set up synchronized subscribers for aligned RGB and Depth frames
        qos = QoSProfile(
            reliability=ReliabilityPolicy.BEST_EFFORT,
            history=HistoryPolicy.KEEP_LAST,
            depth=10
        )

        self.color_sub = message_filters.Subscriber(self, Image, self.color_topic, qos_profile=qos)
        self.depth_sub = message_filters.Subscriber(self, Image, self.depth_topic, qos_profile=qos)

        self.sync = message_filters.ApproximateTimeSynchronizer(
            [self.color_sub, self.depth_sub],
            queue_size=self.sync_queue_size,
            slop=self.sync_slop
        )
        self.sync.registerCallback(self.rgbd_callback)

        self.get_logger().info("Perception pipeline initialized and synchronized.")

    def rgbd_callback(self, color_msg: Image, depth_msg: Image):
        """
        Synchronized callback processing aligned RGB and Depth frames.
        """
        # Step 1: Capture & Convert ROS images to OpenCV formats
        try:
            cv_color = self.bridge.imgmsg_to_cv2(color_msg, desired_encoding='bgr8')
        except CvBridgeError as e:
            self.get_logger().error(f"Failed to convert color image: {str(e)}")
            return

        try:
            # Handle RealSense 16UC1 (mm) or 32FC1 (m)
            if depth_msg.encoding == '16UC1':
                cv_depth = self.bridge.imgmsg_to_cv2(depth_msg, desired_encoding='16UC1')
            else:
                cv_depth = self.bridge.imgmsg_to_cv2(depth_msg, desired_encoding='32FC1')
        except CvBridgeError as e:
            self.get_logger().error(f"Failed to convert depth image: {str(e)}")
            return

        # Step 2 & 3 & 4: Preprocessing -> TensorRT Inference -> NMS Filtering
        raw_detections = self.trt_runner.infer(cv_color)

        # Step 5: Associate Depth via GPU-Accelerated Averaging across bounding boxes
        bboxes = [det[1] for det in raw_detections]
        avg_depths = self.depth_averager.compute_batch_average_depth(cv_depth, bboxes)

        # Step 6: Publish Standardized Custom ROS 2 Message
        out_array = TargetDetectionArray()
        out_array.header = Header()
        out_array.header.stamp = color_msg.header.stamp
        out_array.header.frame_id = color_msg.header.frame_id if color_msg.header.frame_id else "camera_color_optical_frame"

        for (cname, bbox, conf), dist in zip(raw_detections, avg_depths):
            det_msg = TargetDetection()
            det_msg.class_name = str(cname)
            det_msg.bounding_box = [int(bbox[0]), int(bbox[1]), int(bbox[2]), int(bbox[3])]
            det_msg.distance = float(dist)
            det_msg.confidence = float(conf)
            out_array.detections.append(det_msg)

        self.detections_pub.publish(out_array)

        # Optional: Render and publish visual debug image
        if self.publish_debug_image and self.debug_pub.get_subscription_count() > 0:
            debug_img = cv_color.copy()
            for (cname, bbox, conf), dist in zip(raw_detections, avg_depths):
                x1, y1, x2, y2 = bbox
                # Select box color (Green for ore pile, Cyan for hopper, Red for hazard)
                box_color = (0, 255, 0)
                if cname == "hazard":
                    box_color = (0, 0, 255)
                elif cname == "hopper_intake":
                    box_color = (255, 255, 0)

                cv2.rectangle(debug_img, (x1, y1), (x2, y2), box_color, 2)
                label = f"{cname} {conf:.2f} | {dist:.2f}m"
                cv2.putText(debug_img, label, (x1, max(y1 - 8, 15)),
                            cv2.FONT_HERSHEY_SIMPLEX, 0.55, box_color, 2, cv2.LINE_AA)

            try:
                debug_msg = self.bridge.cv2_to_imgmsg(debug_img, encoding='bgr8')
                debug_msg.header = out_array.header
                self.debug_pub.publish(debug_msg)
            except CvBridgeError as e:
                self.get_logger().warning(f"Failed to publish debug image: {str(e)}")


def main(args=None):
    rclpy.init(args=args)
    node = LoaderVisionNode()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
