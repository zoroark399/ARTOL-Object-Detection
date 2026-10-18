# Perception Pipeline & Reflex Safety Walkthrough

## Summary of Accomplishments
We implemented the complete ROS 2 perception and reflex safety subsystem for the **Autonomous Bulk Storage Loader** based on [vision_system_implementation_plan_v2.md](file:///home/ongasp/Desktop/Object%20Detection/vision_system_implementation_plan_v2.md) and tailored specifically for **Ubuntu 20.04.6 LTS** with **ROS 2 Foxy Fitzroy** on the **NVIDIA Jetson Xavier NX**.

---

## 1. Package Architecture Created

All source files are organized under the ROS 2 workspace at [`ros2_ws/src/`](file:///home/ongasp/Desktop/Object%20Detection/ros2_ws/src):

```
ros2_ws/
├── README.md
├── test_pipeline_integration.py
└── src/
    ├── loader_interfaces/
    │   ├── CMakeLists.txt
    │   ├── package.xml
    │   └── msg/
    │       ├── TargetDetection.msg
    │       └── TargetDetectionArray.msg
    └── loader_perception/
        ├── package.xml
        ├── setup.py
        ├── setup.cfg
        ├── config/
        │   └── perception_params.yaml
        ├── launch/
        │   └── perception_pipeline.launch.py
        ├── scripts/
        │   └── export_tensorrt.py
        ├── test/
        │   └── test_perception.py
        └── loader_perception/
            ├── __init__.py
            ├── trt_inference.py
            ├── gpu_depth_averaging.py
            ├── loader_vision_node.py
            ├── edge_detector_node.py
            └── mock_camera_publisher.py
```

---

## 2. Implemented Components

### 2.1 Standardized Custom ROS 2 Interfaces (`loader_interfaces`)
- **[TargetDetection.msg](file:///home/ongasp/Desktop/Object%20Detection/ros2_ws/src/loader_interfaces/msg/TargetDetection.msg)**: Contains `string class_name`, `int32[4] bounding_box`, `float32 distance`, and `float32 confidence`.
- **[TargetDetectionArray.msg](file:///home/ongasp/Desktop/Object%20Detection/ros2_ws/src/loader_interfaces/msg/TargetDetectionArray.msg)**: Aggregates detections with standard `std_msgs/Header header` for frame synchronization (`camera_color_optical_frame`).

### 2.2 Core Perception Pipeline Node (`loader_vision_node`)
Located in [loader_vision_node.py](file:///home/ongasp/Desktop/Object%20Detection/ros2_ws/src/loader_perception/loader_perception/loader_vision_node.py):
1. **Capture**: Synchronized subscription to `/camera/color/image_raw` and `/camera/aligned_depth_to_color/image_raw` using `message_filters.ApproximateTimeSynchronizer`.
2. **Preprocess**: 640x640 letterboxing, BGR-to-RGB conversion, normalization to `[0.0, 1.0]`, and NCHW memory formatting.
3. **Inference**: High-speed YOLOv8n execution via [trt_inference.py](file:///home/ongasp/Desktop/Object%20Detection/ros2_ws/src/loader_perception/loader_perception/trt_inference.py) using TensorRT 8.5 `execute_async_v2` with PyCUDA device bindings on the Jetson Xavier NX GPU, with built-in simulation fallback for development workstations.
4. **Filter**: Bounding box extraction, confidence thresholding (`conf >= 0.60`), and Non-Maximum Suppression (`cv2.dnn.NMSBoxes`).
5. **Associate Depth**: Computes average depth across all valid pixels inside each bounding box using [gpu_depth_averaging.py](file:///home/ongasp/Desktop/Object%20Detection/ros2_ws/src/loader_perception/loader_perception/gpu_depth_averaging.py) on the GPU (via CuPy/CUDA), correctly rejecting infrared dropped zeros and noisy reflections.
6. **Publish**: Publishes `TargetDetectionArray` to `/perception/detections` and visual debug overlay to `/perception/debug_image`.

### 2.3 Reflex Safety Module (`edge_detector_node`)
Located in [edge_detector_node.py](file:///home/ongasp/Desktop/Object%20Detection/ros2_ws/src/loader_perception/loader_perception/edge_detector_node.py):
- Continuously inspects a 3D ground corridor directly in front of the vehicle tracks.
- Automatically calibrates nominal flat-ground distance on startup.
- Evaluates drop-offs, trenches, and pits ($\Delta d > 0.25$ m).
- Detects cliff edges where infrared light fails to reflect ($< 20\%$ valid pixels returned).
- Publishes `/safety/edge_detected` (`std_msgs/msg/Bool`) to immediately override Nav2 and trigger a hardware halt.
- Publishes real-time telemetry to `/safety/ground_distance` (`std_msgs/msg/Float32`).

### 2.4 Launch & Configuration
- **[perception_params.yaml](file:///home/ongasp/Desktop/Object%20Detection/ros2_ws/src/loader_perception/config/perception_params.yaml)**: Declarative configuration for topics, model path, thresholds, ground ROI bounds, and safety deltas.
- **[perception_pipeline.launch.py](file:///home/ongasp/Desktop/Object%20Detection/ros2_ws/src/loader_perception/launch/perception_pipeline.launch.py)**: ROS 2 launch file to launch both nodes simultaneously with parameter overrides.
- **[export_tensorrt.py](file:///home/ongasp/Desktop/Object%20Detection/ros2_ws/src/loader_perception/scripts/export_tensorrt.py)**: Standalone FP16 TensorRT `.engine` exporter for YOLOv8n.

---

## 3. Verification & Validation Results

### 3.1 Build Verification
Both packages were built cleanly using `colcon build`:
```bash
colcon build --symlink-install
# Output: Summary: 2 packages finished [3.60s] (0 errors, 0 warnings)
```

Custom ROS 2 interfaces verified:
```bash
ros2 interface show loader_interfaces/msg/TargetDetection
ros2 interface show loader_interfaces/msg/TargetDetectionArray
```

### 3.2 Unit Test Execution
All unit tests in [test_perception.py](file:///home/ongasp/Desktop/Object%20Detection/ros2_ws/src/loader_perception/test/test_perception.py) passed:
- `test_gpu_depth_averaging_basic`: Verified average depth calculation over 2D ROI.
- `test_gpu_depth_averaging_zero_rejection`: Verified dropped RealSense pixels (`depth == 0`) are excluded from average depth calculation.
- `test_gpu_depth_averaging_float32`: Verified metric scaling for 32FC1 depth frames.
- `test_gpu_depth_averaging_batch`: Verified multi-detection batch averaging.
- `test_letterbox_dimensions`: Verified aspect-ratio preserving padding for 640x640 input.

```
============================== 5 passed in 0.39s ===============================
```

### 3.3 End-to-End Pipeline Integration Test
Executed [test_pipeline_integration.py](file:///home/ongasp/Desktop/Object%20Detection/ros2_ws/test_pipeline_integration.py) running the `MockCameraPublisher`, `LoaderVisionNode`, and `EdgeDetectorNode`:
- Collected 50 `TargetDetectionArray` frames synchronized at 10 Hz.
- Verified target detection: `class='ore_pile'`, `bbox=[160, 168, 480, 360]`, `distance=2.40m`, `confidence=0.92`.
- Verified ground distance telemetry: `2.50m`.
- Verified safety reflex topic `/safety/edge_detected` triggered and published appropriately.

### 3.4 Launch File Execution
Executed `ros2 launch loader_perception perception_pipeline.launch.py`:
- `loader_vision_node` and `edge_detector_node` launched cleanly with synchronized callbacks active.

---

## 4. Jetson Xavier NX Deployment Guide

To run on your Jetson Xavier NX running Ubuntu 20.04 LTS and ROS 2 Foxy:
```bash
# 1. Source ROS 2 Foxy
source /opt/ros/foxy/setup.bash

# 2. Build the workspace
cd "/home/ongasp/Desktop/Object Detection/ros2_ws"
colcon build --symlink-install
source install/setup.bash

# 3. Export your trained YOLOv8n model to TensorRT 8.5 FP16 engine:
python3 src/loader_perception/scripts/export_tensorrt.py \
    --weights /path/to/best.pt \
    --imgsz 640 \
    --device 0 \
    --format engine

# 4. Launch perception and reflex safety pipeline:
ros2 launch loader_perception perception_pipeline.launch.py \
    engine_path:=/path/to/yolov8n.engine
```
