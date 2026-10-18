# ROS 2 Perception Pipeline & Reflex Safety Implementation Plan
## Tailored for Ubuntu 20.04.6 LTS & ROS 2 Foxy Fitzroy (NVIDIA Jetson Xavier NX)

## Goal Description
Implement the complete ROS 2 perception and vision safety subsystem for the **Autonomous Bulk Storage Loader** based on [vision_system_implementation_plan_v2.md](file:///home/ongasp/Desktop/Object%20Detection/vision_system_implementation_plan_v2.md).

This updated plan is tailored specifically to run natively on:
- **Target Hardware**: NVIDIA Jetson Xavier NX
- **Operating System**: Ubuntu 20.04.6 LTS (JetPack 5.1.x / L4T 35.x)
- **ROS 2 Distribution**: **ROS 2 Foxy Fitzroy** (Python 3.8)
- **Inference Runtime**: TensorRT 8.x (specifically TensorRT 8.5.x via CUDA 11.4)
- **Camera**: Intel RealSense D435i (aligned RGB-D)

```mermaid
graph TD
    subgraph Sensors ["Intel RealSense D435i (RealSense ROS2 Foxy)"]
        RGB["/camera/color/image_raw<br/>(sensor_msgs/Image)"]
        Depth["/camera/aligned_depth_to_color/image_raw<br/>(sensor_msgs/Image 16UC1/32FC1)"]
    end

    subgraph PerceptionNode ["loader_vision_node (ROS 2 Foxy / Python 3.8)"]
        Sync["ApproximateTimeSynchronizer<br/>(Foxy message_filters)"]
        Preproc["Preprocessing & Letterbox<br/>(640x640, BGR->RGB, FP16)"]
        TRT["TensorRT 8.x Engine Runner<br/>(execute_async_v2 + bindings on Jetson GPU)"]
        NMS["NMS & Confidence Filtering<br/>(cv2.dnn.NMSBoxes)"]
        GPUDepth["GPU-Accelerated Depth Averaging<br/>(CuPy / CUDA non-zero pixel reduction)"]
        PubDetect["Publisher<br/>/perception/detections (TargetDetectionArray)"]
        PubDebug["Publisher<br/>/perception/debug_image (sensor_msgs/Image)"]
    end

    subgraph SafetyNode ["edge_detector_node (Reflex Safety)"]
        GroundROI["Track Corridor Depth ROI"]
        DistanceMonitor["Baseline Distance &<br/>Drop-off/Pit Delta Logic"]
        PubSafety["Publisher<br/>/safety/edge_detected (std_msgs/Bool)"]
        PubDist["Publisher<br/>/safety/ground_distance (std_msgs/Float32)"]
    end

    subgraph Downstream ["Vehicle Subsystems"]
        Nav2["Nav2 & Mapping Subsystem"]
        Reflex["Reflex Safety Controller<br/>(Emergency Halt Override)"]
    end

    RGB --> Sync
    Depth --> Sync
    Depth --> GroundROI
    Sync --> Preproc --> TRT --> NMS --> GPUDepth --> PubDetect
    GPUDepth --> PubDebug
    PubDetect --> Nav2
    GroundROI --> DistanceMonitor --> PubSafety & PubDist
    PubSafety -->|Bypasses Nav2 for Immediate Halt| Reflex
```

---

## Compatibility Analysis: ROS 2 Foxy on Ubuntu 20.04.6 LTS

Will the proposed architecture work on Ubuntu 20.04 + ROS 2 Foxy? **Yes, absolutely**, provided we implement four critical adaptations:

| Subsystem Component | Newer ROS 2 (Humble/Jazzy) | ROS 2 Foxy (Ubuntu 20.04) Adaptation in this Plan |
| :--- | :--- | :--- |
| **Python Version** | Python 3.10+ (`list[int]`, union `|`, match-case) | **Python 3.8 Strict Syntax**: Use `typing.List`, `typing.Tuple`, `typing.Optional`, standard `if/elif` blocks. |
| **TensorRT API** | TRT 8.6+ / 10+ (`execute_async_v3`, `set_tensor_address`) | **TensorRT 8.5.x API (JetPack 5)**: Use `context.execute_async_v2(bindings, stream_handle)` with pre-allocated device memory pointers. Support dynamic detection so code works across both TRT 8.x and newer versions. |
| **Package Build System** | PEP 621 / modern `setup.cfg` | **Standard Foxy `setup.py`**: Explicit `entry_points` (`console_scripts`), explicit `data_files` for launch files, parameter YAMLs, and `package.xml`. |
| **Message Generation** | `rosidl_default_generators` | **Foxy `rosidl_generate_interfaces`**: Fully supported in Foxy CMake. Uses exact Foxy IDL primitives (`int32[4] bounding_box`). |
| **`message_filters`** | `message_filters.ApproximateTimeSynchronizer` | Fully supported in Foxy with `Subscriber` and `ApproximateTimeSynchronizer(fs, queue_size, slop)`. |

---

## User Review Required

> [!IMPORTANT]
> **JetPack & TensorRT Version on your Jetson Xavier NX**:
> Ubuntu 20.04 on Jetson Xavier NX corresponds to **JetPack 5.x** (JetPack 5.0, 5.1, or 5.1.2; L4T 35.x). This comes bundled with:
> - CUDA 11.4
> - TensorRT 8.5.2
> - Python 3.8
> 
> Our TensorRT inference engine wrapper will specifically target the **TensorRT 8.x API (`execute_async_v2` with PyCUDA / CUDA runtime bindings)** to ensure 100% out-of-the-box compatibility without API deprecation or missing symbol errors.

> [!TIP]
> **Cross-Platform Dual Compatibility**:
> The nodes will be designed with robust fallbacks:
> 1. Native Jetson mode: TensorRT 8.x + CuPy/CUDA GPU depth averaging.
> 2. Development/Host mode: ONNXRuntime/OpenCV DNN + NumPy vectorized depth averaging.
> This allows you to develop and test on your PC/laptop or simulation environment even before deploying onto the physical Jetson Xavier NX.

---

## Open Questions

> [!NOTE]
> 1. **Intel RealSense ROS 2 Driver in Foxy**:
>    On ROS 2 Foxy, the standard RealSense package is `realsense2_camera`. In Foxy, the default topics are usually:
>    - Color: `/camera/color/image_raw`
>    - Depth (aligned): `/camera/aligned_depth_to_color/image_raw`
>    We have set these as defaults in our parameters, with YAML configurability if your launch file namespaced them under `/camera/camera/...`.
> 2. **Reflex Safety Topic**:
>    The edge detector publishes `/safety/edge_detected` (`std_msgs/msg/Bool`) and `/safety/ground_distance` (`std_msgs/msg/Float32`). If your reflex module expects an additional custom message or twist override, we can easily add a direct `/cmd_vel` zero-publisher emergency interlock option.

---

## Proposed Changes (Foxy-Specific Specifications)

### Component 1: `loader_interfaces` (ROS 2 Custom Messages)

Located in `ros2_ws/src/loader_interfaces/`.

#### [NEW] `msg/TargetDetection.msg`
Matches Section 5 of the specification:
```ros2
# Identified object category (e.g., "ore_pile", "hazard", "hopper_intake")
string class_name

# 2D pixel coordinates: [x_min, y_min, x_max, y_max]
int32[4] bounding_box

# Calculated average depth across the bounding box (in meters)
float32 distance

# Detection probability / confidence score [0.0 - 1.0]
float32 confidence
```

#### [NEW] `msg/TargetDetectionArray.msg`
Aggregate array message:
```ros2
std_msgs/Header header
loader_interfaces/TargetDetection[] detections
```

#### [NEW] `CMakeLists.txt` (ROS 2 Foxy Compliant)
```cmake
cmake_minimum_required(VERSION 3.8)
project(loader_interfaces)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(std_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/TargetDetection.msg"
  "msg/TargetDetectionArray.msg"
  DEPENDENCIES std_msgs
)

ament_export_dependencies(rosidl_default_runtime)
ament_package()
```

#### [NEW] `package.xml`
```xml
<?xml version="1.0"?>
<?xml-model href="http://download.ros.org/schema/package_format3.xsd" schematypens="http://www.w3.org/2001/XMLSchema"?>
<package format="3">
  <name>loader_interfaces</name>
  <version>1.0.0</version>
  <description>Custom ROS 2 messages for Autonomous Bulk Storage Loader perception</description>
  <maintainer email="ongasp@todo.todo">Ongareesh Sivasankar</maintainer>
  <license>Apache-2.0</license>

  <buildtool_depend>ament_cmake</buildtool_depend>
  <buildtool_depend>rosidl_default_generators</buildtool_depend>

  <depend>std_msgs</depend>
  <exec_depend>rosidl_default_runtime</exec_depend>

  <member_of_group>rosidl_interface_packages</member_of_group>

  <export>
    <build_type>ament_cmake</build_type>
  </export>
</package>
```

---

### Component 2: `loader_perception` (ROS 2 Foxy Python 3.8 Package)

Located in `ros2_ws/src/loader_perception/`.

#### [NEW] `loader_perception/trt_inference.py` (TensorRT 8.5.x on Jetson Xavier NX)
Engine runner designed specifically for JetPack 5 / TensorRT 8.x:
```python
# TensorRT 8.x Execution Context pattern
import tensorrt as trt
import pycuda.driver as cuda
import pycuda.autoinit

class TensorRT8Runner:
    def __init__(self, engine_path: str):
        self.logger = trt.Logger(trt.Logger.WARNING)
        with open(engine_path, "rb") as f, trt.Runtime(self.logger) as runtime:
            self.engine = runtime.deserialize_cuda_engine(f.read())
        self.context = self.engine.create_execution_context()
        self.stream = cuda.Stream()
        
        # Allocate page-locked host memory and device GPU buffers
        self.bindings = []
        for binding in self.engine:
            size = trt.volume(self.engine.get_binding_shape(binding))
            dtype = trt.nptype(self.engine.get_binding_dtype(binding))
            host_mem = cuda.pagelocked_empty(size, dtype)
            device_mem = cuda.mem_alloc(host_mem.nbytes)
            self.bindings.append(int(device_mem))
            if self.engine.binding_is_input(binding):
                self.input_host = host_mem
                self.input_device = device_mem
            else:
                self.output_host = host_mem
                self.output_device = device_mem

    def infer(self, input_data: np.ndarray) -> np.ndarray:
        np.copyto(self.input_host, input_data.ravel())
        cuda.memcpy_htod_async(self.input_device, self.input_host, self.stream)
        # execute_async_v2 is the verified TensorRT 8.5 API
        self.context.execute_async_v2(bindings=self.bindings, stream_handle=self.stream.handle)
        cuda.memcpy_dtoh_async(self.output_host, self.output_device, self.stream)
        self.stream.synchronize()
        return self.output_host
```
*Note: Also includes an automatic ONNX/CPU fallback runner for non-CUDA testing environments.*

#### [NEW] `loader_perception/gpu_depth_averaging.py`
GPU-accelerated depth averaging module:
- Implements CuPy / CUDA accelerated array reduction across bounding boxes:
  - Valid pixel filtering: filters out RealSense infrared dropped values (`depth == 0` or NaN).
  - Calculates average depth strictly over valid pixels in the bounding box.
  - Converts raw depth (16UC1 millimeters or 32FC1 meters) to metric meters.
- Includes vectorized NumPy fallback with identical mathematical results.

#### [NEW] `loader_perception/loader_vision_node.py`
Sequential perception node (Python 3.8 / ROS 2 Foxy):
1. **Capture**: Subscribes to `/camera/color/image_raw` and `/camera/aligned_depth_to_color/image_raw` using `message_filters.ApproximateTimeSynchronizer`.
2. **Preprocess**: Letterboxes input image to 640x640, converts BGR to RGB, normalizes to `[0.0, 1.0]`, transposes to NCHW.
3. **Inference**: Executes YOLOv8n TensorRT 8.x `.engine`.
4. **Filter**: Parses boxes, applies confidence threshold (e.g. 0.60), runs `cv2.dnn.NMSBoxes`.
5. **Associate Depth**: Computes GPU average depth across each ore pile detection bounding box.
6. **Publish**: Publishes `loader_interfaces/msg/TargetDetectionArray` to `/perception/detections`, and visual debug stream to `/perception/debug_image`.

#### [NEW] `loader_perception/edge_detector_node.py`
Reflex safety module for front ground distance monitoring:
- Subscribes to aligned depth frame `/camera/aligned_depth_to_color/image_raw`.
- Extracts ground ROI directly in front of the vehicle tracks.
- Monitors baseline ground distance using exponential moving average.
- Triggers edge/pit hazard:
  - If measured distance increases beyond `nominal + pit_threshold` (pit/hole).
  - If valid depth returns drop below threshold (cliff / floor drop-off beyond sensor range).
  - If measured distance decreases abruptly (step / obstacle).
- Publishes `/safety/edge_detected` (`std_msgs/msg/Bool`) to immediately trigger emergency halt.
- Publishes `/safety/ground_distance` (`std_msgs/msg/Float32`) for telemetry.

#### [NEW] `loader_perception/setup.py` (ROS 2 Foxy / Python 3.8 Compliant)
```python
from setuptools import setup, find_packages
import os
from glob import glob

package_name = 'loader_perception'

setup(
    name=package_name,
    version='1.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages', ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        (os.path.join('share', package_name, 'launch'), glob('launch/*.launch.py')),
        (os.path.join('share', package_name, 'config'), glob('config/*.yaml')),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='Ongareesh Sivasankar',
    maintainer_email='ongasp@todo.todo',
    description='ROS 2 Foxy perception and reflex safety package for autonomous bulk storage loader',
    license='Apache-2.0',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'loader_vision_node = loader_perception.loader_vision_node:main',
            'edge_detector_node = loader_perception.edge_detector_node:main',
            'mock_camera_publisher = loader_perception.mock_camera_publisher:main',
        ],
    },
)
```

#### [NEW] `loader_perception/config/perception_params.yaml`
ROS 2 parameter configuration file with default topics, model path, confidence threshold, NMS threshold, and reflex safety ground thresholds.

#### [NEW] `loader_perception/launch/perception_pipeline.launch.py`
Foxy-compatible ROS 2 launch file to launch both nodes with parameter files and topic remappings.

#### [NEW] `loader_perception/scripts/export_tensorrt.py`
Standalone script to export YOLOv8n (`.pt` or `.onnx`) to TensorRT 8.5 `.engine` on the Jetson Xavier NX with FP16 precision.

---

## Verification Plan

### 1. Build Verification
```bash
source /opt/ros/foxy/setup.bash  # on Jetson
cd "/home/ongasp/Desktop/Object Detection/ros2_ws"
colcon build --packages-select loader_interfaces loader_perception
```

### 2. Interface Verification
```bash
source install/setup.bash
ros2 interface show loader_interfaces/msg/TargetDetection
ros2 interface show loader_interfaces/msg/TargetDetectionArray
```

### 3. Pipeline & Reflex Test
```bash
# Terminal 1: Mock camera publisher
ros2 run loader_perception mock_camera_publisher

# Terminal 2: Launch perception and safety pipeline
ros2 launch loader_perception perception_pipeline.launch.py

# Terminal 3: Verify outputs
ros2 topic echo /perception/detections --once
ros2 topic echo /safety/edge_detected
```
