# Autonomous Bulk Storage Loader: Vision & Perception ROS 2 Pipeline

This repository contains the ROS 2 packages implementing the perception pipeline and reflex safety interlock for the **Autonomous Bulk Storage Loader**, based on `vision_system_implementation_plan_v2.md`.

Target Deployment Platform:
- **Vehicle System**: Autonomous Bulk Storage Loader
- **Compute Unit**: NVIDIA Jetson Xavier NX (JetPack 5.1.x / L4T 35.x)
- **Host OS**: Ubuntu 20.04.6 LTS / Python 3.8
- **Middleware**: ROS 2 Foxy Fitzroy (also tested and compatible with newer ROS 2 distros)
- **Sensor**: Intel RealSense D435i RGB-D Camera
- **Model**: YOLOv8n (nano) with FP16 TensorRT `.engine` acceleration

---

## 1. Package Architecture

```
ros2_ws/
├── src/
│   ├── loader_interfaces/              # Custom ROS 2 Interface Package (CMake / rosidl)
│   │   ├── msg/
│   │   │   ├── TargetDetection.msg     # Single object detection with GPU average depth
│   │   │   └── TargetDetectionArray.msg# Synchronized detection array with header
│   │   ├── CMakeLists.txt
│   │   └── package.xml
│   │
│   └── loader_perception/              # Python Perception & Reflex Safety Package
│       ├── config/
│       │   └── perception_params.yaml  # Configurable ROS 2 parameters & thresholds
│       ├── launch/
│       │   └── perception_pipeline.launch.py # Launches perception + safety nodes
│       ├── loader_perception/
│       │   ├── __init__.py
│       │   ├── trt_inference.py        # TensorRT 8.5 execute_async_v2 GPU engine wrapper
│       │   ├── gpu_depth_averaging.py  # GPU-accelerated depth averaging (CuPy/CUDA)
│       │   ├── loader_vision_node.py   # 6-step sequential perception pipeline node
│       │   ├── edge_detector_node.py   # RealSense ground reflex edge & pit detector
│       │   └── mock_camera_publisher.py# Synthetic test generator for offline verification
│       ├── scripts/
│       │   └── export_tensorrt.py      # YOLOv8n PyTorch to TensorRT FP16 exporter
│       ├── test/
│       │   └── test_perception.py      # Unit tests (PyTest)
│       ├── package.xml
│       ├── setup.py
│       └── setup.cfg
└── test_pipeline_integration.py        # End-to-end integration test runner
```

---

## 2. Custom ROS 2 Interfaces

### `loader_interfaces/msg/TargetDetection.msg`
```ros2
# Identified object category (e.g. "ore_pile", "hazard", "hopper_intake")
string class_name

# 2D pixel coordinates of detection: [x_min, y_min, x_max, y_max]
int32[4] bounding_box

# Calculated average depth across bounding box (in meters)
float32 distance

# Detection probability / confidence score [0.0 - 1.0]
float32 confidence
```

### `loader_interfaces/msg/TargetDetectionArray.msg`
```ros2
std_msgs/Header header
TargetDetection[] detections
```

Published topic: `/perception/detections`

---

## 3. Core Perception Pipeline Sequence

The perception node (`loader_vision_node`) executes a strict sequential pipeline:
1. **Capture**: Synchronize aligned RGB and Depth frames from Intel RealSense D435i using `message_filters.ApproximateTimeSynchronizer`.
2. **Preprocess**: Letterbox input image to 640x640, convert BGR to RGB, normalize to $[0, 1]$, format into NCHW FP16/FP32 tensor.
3. **Inference**: High-speed inference using NVIDIA Jetson Xavier NX GPU via TensorRT 8.5 (`execute_async_v2` with PyCUDA device bindings).
4. **Filter**: Non-Maximum Suppression (`cv2.dnn.NMSBoxes`) and confidence thresholding ($conf \ge 0.60$).
5. **Associate Depth**: Extract depth values for all valid non-zero pixels within the detected bounding box and compute their overall average on the GPU using CuPy / CUDA kernels.
6. **Publish Detections**: Publish `TargetDetectionArray` to `/perception/detections` for Nav2 and SLAM, and optional debug overlay to `/perception/debug_image`.

---

## 4. Reflex Safety Module (`edge_detector_node`)

Monitors the ground corridor directly in front of the robot's tracks:
- **Baseline Calibration**: Automatically learns nominal ground distance during startup on flat ground.
- **Pit / Drop-Off Trigger**: Detects sudden increase in ground distance ($\Delta d > 0.25$ m).
- **Cliff / Void Trigger**: Detects sudden loss of infrared depth returns ($< 20\%$ valid reflections), indicating an open drop or edge beyond range.
- **Obstacle Trigger**: Detects sudden decrease in distance ($\Delta d < -0.30$ m).
- **Reflex Override**: Publishes `/safety/edge_detected` (`std_msgs/msg/Bool`) to immediately bypass Nav2 and halt the drivetrain.
- **Telemetry**: Publishes real-time ground distance to `/safety/ground_distance` (`std_msgs/msg/Float32`).

---

## 5. Deployment on NVIDIA Jetson Xavier NX (Ubuntu 20.04 / ROS 2 Foxy)

### 5.1 Build the Packages
```bash
# Source ROS 2 Foxy
source /opt/ros/foxy/setup.bash

# Navigate to workspace
cd ~/Desktop/Object\ Detection/ros2_ws

# Build packages
colcon build --symlink-install

# Source workspace
source install/setup.bash
```

### 5.2 Export YOLOv8n to TensorRT FP16 Engine
On the Jetson Xavier NX:
```bash
python3 src/loader_perception/scripts/export_tensorrt.py \
    --weights /path/to/best.pt \
    --imgsz 640 \
    --device 0 \
    --format engine
```
This generates `yolov8n.engine` optimized for Jetson Xavier NX GPU tensor cores.

### 5.3 Launch the Complete Pipeline
```bash
ros2 launch loader_perception perception_pipeline.launch.py \
    engine_path:=/path/to/yolov8n.engine
```

### 5.4 Test / Offline Simulation Mode
If running on a developer laptop or workstation without RealSense camera hardware:
```bash
# Terminal 1: Launch synthetic camera publisher (publishes at 10 Hz)
ros2 run loader_perception mock_camera_publisher

# Terminal 2: Launch perception and safety pipeline
ros2 launch loader_perception perception_pipeline.launch.py

# Terminal 3: Inspect perception detections
ros2 topic echo /perception/detections

# Terminal 4: Inspect safety reflex status
ros2 topic echo /safety/edge_detected
```

### 5.5 Run Automated Tests
```bash
# Run unit tests
python3 -m pytest src/loader_perception/test/test_perception.py

# Run end-to-end integration test
python3 test_pipeline_integration.py
```
