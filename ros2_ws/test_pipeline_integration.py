#!/usr/bin/env python3
"""
End-to-End Pipeline Integration Test.
Spins up MockCameraPublisher, LoaderVisionNode, and EdgeDetectorNode,
verifies that /perception/detections and /safety/edge_detected receive messages,
and checks message content integrity.
"""

import sys
import time
import rclpy
from rclpy.executors import MultiThreadedExecutor

from loader_perception.mock_camera_publisher import MockCameraPublisher
from loader_perception.loader_vision_node import LoaderVisionNode
from loader_perception.edge_detector_node import EdgeDetectorNode
from loader_interfaces.msg import TargetDetectionArray
from std_msgs.msg import Bool, Float32


def run_pipeline_test():
    rclpy.init()
    executor = MultiThreadedExecutor()

    mock_pub = MockCameraPublisher()
    vision_node = LoaderVisionNode()
    edge_node = EdgeDetectorNode()

    executor.add_node(mock_pub)
    executor.add_node(vision_node)
    executor.add_node(edge_node)

    received_detections = []
    received_safety = []
    received_distances = []

    test_sub_node = rclpy.create_node('pipeline_test_subscriber')

    def det_callback(msg):
        received_detections.append(msg)

    def edge_callback(msg):
        received_safety.append(msg)

    def dist_callback(msg):
        received_distances.append(msg)

    test_sub_node.create_subscription(TargetDetectionArray, '/perception/detections', det_callback, 10)
    test_sub_node.create_subscription(Bool, '/safety/edge_detected', edge_callback, 10)
    test_sub_node.create_subscription(Float32, '/safety/ground_distance', dist_callback, 10)

    executor.add_node(test_sub_node)

    print("Running nodes for 5 seconds to collect synchronized pipeline frames...")
    start_time = time.time()
    while time.time() - start_time < 5.0:
        executor.spin_once(timeout_sec=0.1)

    print(f"Collected {len(received_detections)} TargetDetectionArray messages.")
    print(f"Collected {len(received_safety)} /safety/edge_detected messages.")
    print(f"Collected {len(received_distances)} /safety/ground_distance messages.")

    # Validation Checks
    assert len(received_detections) > 0, "No perception detections received!"
    assert len(received_safety) > 0, "No edge detection safety signals received!"
    assert len(received_distances) > 0, "No ground distance measurements received!"

    sample_det = received_detections[-1]
    print(f"Sample detection header: frame_id='{sample_det.header.frame_id}', timestamp={sample_det.header.stamp.sec}.{sample_det.header.stamp.nanosec}")
    print(f"Number of detected targets in frame: {len(sample_det.detections)}")
    for d in sample_det.detections:
        print(f"  Target: class='{d.class_name}', bbox={list(d.bounding_box)}, distance={d.distance:.2f}m, conf={d.confidence:.2f}")
        assert d.class_name in ["ore_pile", "hopper_intake", "hazard"]
        assert len(d.bounding_box) == 4
        assert d.distance > 0.0, "Computed distance should be positive non-zero!"
        assert 0.0 <= d.confidence <= 1.0

    sample_dist = received_distances[-1].data
    print(f"Sample measured ground distance: {sample_dist:.2f} meters")
    assert sample_dist > 0.5, "Ground distance should be a plausible positive metric value"

    # Cleanup
    mock_pub.destroy_node()
    vision_node.destroy_node()
    edge_node.destroy_node()
    test_sub_node.destroy_node()
    rclpy.shutdown()

    print(">>> ALL INTEGRATION VALIDATIONS PASSED SUCCESSFULLY! <<<")
    return True


if __name__ == '__main__':
    success = run_pipeline_test()
    if not success:
        sys.exit(1)
