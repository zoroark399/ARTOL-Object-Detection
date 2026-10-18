# Autonomous Bulk Storage Loader: Vision & Perception Implementation Specification

**Context for AI Agent:** You are an expert Robotics Software Engineer specializing in ROS 2 and Computer Vision. Your task is to implement the perception pipeline for an autonomous bulk storage loader. This pipeline must detect targets using YOLOv8n, align the 2D bounding boxes with an aligned depth image, de-project the target into 3D space using the camera's pinhole model, and publish a TF-transformed `PoseStamped` for the navigation stack.

---

## Phase 1: Model Training & Export Pipeline

Before writing the ROS 2 node, the AI agent must provide scripts to train and export the YOLO model.

### 1.1 Dataset & Classes
*   **Target Classes:** 
    0. `hopper_intake` (The target bin/rim where material is deposited)
    1. `material_pile` (The stockpile of bulk material)
    2. `hazard` (Dynamic obstacles, personnel)
*   **Data Augmentations Required:** Emulate industrial conditions. The training script must utilize Albumentations to apply:
    *   Random Brightness/Contrast (variable warehouse lighting).
    *   Gaussian Blur & Motion Blur (camera vibration).
    *   Random Fog/Haze (simulating airborne dust/particulates).

### 1.2 Export Specifications
*   The model must be trained using `ultralytics`.
*   The AI must write a Python script to export the trained `best.pt` to **TensorRT (`.engine`)** or **ONNX (`.onnx`)** with FP16 precision to ensure inference latency stays under 15ms per frame on the target edge hardware.

---

## Phase 2: ROS 2 Node Architecture (`loader_vision_node`)

The AI must generate a ROS 2 (Humble/Jazzy) Python node utilizing `cv_bridge`, `message_filters`, `tf2_ros`, and `ultralytics`.

### 2.1 ROS Interfaces
*   **Subscribers:**
    *   `/camera/color/image_raw` (`sensor_msgs/msg/Image`)
    *   `/camera/depth/image_rect_raw` (`sensor_msgs/msg/Image`) - *Must be geometrically aligned to the color frame.*
    *   `/camera/camera_info` (`sensor_msgs/msg/CameraInfo`) - *Needed for intrinsic matrix extraction.*
*   **Publishers:**
    *   `/perception/target_pose` (`geometry_msgs/msg/PoseStamped`) - *The 3D coordinates of the hopper intake.*
    *   `/perception/debug_image` (`sensor_msgs/msg/Image`) - *RGB image with drawn bounding boxes and depth text.*
    *   `/perception/markers` (`visualization_msgs/msg/MarkerArray`) - *Rviz2 visualizers (spheres at target 3D locations).*

### 2.2 Synchronization Logic
*   Use `message_filters.ApproximateTimeSynchronizer` to capture the Color Image, Depth Image, and Camera Info that have matching timestamps (queue size ~10, slop ~0.05s).

---

## Phase 3: Core Algorithm Requirements (The Callback)

The AI must implement the following sequential logic inside the synchronized callback function:

### Step A: Inference & Bounding Box Extraction
1. Convert ROS Color Image to OpenCV matrix (`bgr8`).
2. Pass the image to the YOLOv8 model.
3. Extract bounding boxes `[x1, y1, x2, y2]`, confidence scores, and class IDs.
4. Filter out detections below a configurable confidence threshold (e.g., 0.70).

### Step B: Robust Depth Extraction (Crucial for Bulk Storage)
*Do not just extract the center pixel depth, as it is prone to noise.*
1. Convert ROS Depth Image to OpenCV matrix (`32FC1` or `16UC1` depending on driver).
2. For a detected `hopper_intake`, define a Region of Interest (ROI) in the depth image corresponding to the bounding box.
3. **Shrink the ROI:** Take the center 30% of the bounding box to avoid edge bleed (where depth pixels might belong to the background wall instead of the hopper rim).
4. **Statistical Filtering:** Extract all non-zero depth values in this shrunk ROI. Calculate the **Median** depth ($Z$). 

### Step C: 3D De-projection (Pinhole Math)
Using the intrinsic parameters $(f_x, f_y, c_x, c_y)$ from `/camera/camera_info`:
1. Calculate the center of the bounding box: $u = (x1 + x2) / 2$, $v = (y1 + y2) / 2$.
2. Compute Cartesian coordinates in the camera's optical frame:
   *   $X_{cam} = (u - c_x) \times Z / f_x$
   *   $Y_{cam} = (v - c_y) \times Z / f_y$
   *   $Z_{cam} = Z$

### Step D: TF2 Transformation
1. The point $(X_{cam}, Y_{cam}, Z_{cam})$ is in `camera_color_optical_frame`.
2. Use `tf2_ros.Buffer.lookup_transform` to transform this point into the `odom` or `map` frame so the Navigation stack can use it.
3. Construct the `PoseStamped` message and publish it.

---

## Phase 4: AI Agent Task Prompts

*You can copy-paste these blocks sequentially to your AI coding assistant to build the system module by module.*

### Task Prompt 1: Training & Export Script
> "Write a Python script using the Ultralytics library to train a YOLOv8n model on a custom dataset (`data.yaml`). Implement custom Albumentations within the training pipeline specifically tailored for a dusty, industrial environment (heavy use of Gaussian blur, random fog/haze, and variable lighting). After training, write the code to export the weights to ONNX format with FP16 precision."

### Task Prompt 2: Core ROS 2 Node Skeleton & Synchronization
> "Create a ROS 2 Python node named `loader_vision_node`. Set up an `ApproximateTimeSynchronizer` via `message_filters` that subscribes to `/camera/color/image_raw`, `/camera/depth/image_raw`, and `/camera/camera_info`. Inside the callback, convert the images using `cv_bridge` and extract the camera intrinsics (fx, fy, cx, cy). Just print the center pixel depth of the image to verify synchronization works. Ensure the node is structured cleanly with OOP."

### Task Prompt 3: YOLO Inference & Depth Math
> "Expand the `loader_vision_node` callback. Run inference on the color image using a loaded YOLOv8 ONNX model. For any bounding box detected as class `0` (hopper), extract a 30% center-cropped ROI from the corresponding depth image. Calculate the median depth value of non-zero pixels in that ROI. Then, use the camera intrinsics to de-project the 2D bounding box center $(u, v)$ and median depth $Z$ into a 3D point $(X, Y, Z)$ in the camera frame. Draw the bounding box and computed 3D coordinates on a debug image and publish it."

### Task Prompt 4: TF2 Transformation and Output
> "Add a `tf2_ros` Buffer and TransformListener to the node. Transform the calculated 3D point from the `camera_color_optical_frame` into the `base_link` frame. Construct a `geometry_msgs/PoseStamped` message with this transformed point (set orientation to a default quaternion) and publish it to `/perception/target_pose`. Also, publish a `visualization_msgs/Marker` (a green sphere) at this location so I can view the target in RViz2."