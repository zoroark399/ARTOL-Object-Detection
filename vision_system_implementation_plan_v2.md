# Vision & Perception Implementation Plan: Autonomous Bulk Storage Loader

## Agent Instructions
You are an expert Robotics and Computer Vision AI assistant. Your task is to generate ROS 2 (Humble/Jazzy) packages, Python/C++ nodes, and custom message definitions based strictly on the architectural blueprint below. The target hardware is an NVIDIA Jetson Xavier NX and an Intel RealSense D435i.

---

## 1. Core Perception Pipeline Sequence
The perception module must process RGB-D frames to identify ore piles and determine their distance in a strict sequential pipeline[cite: 25]. Implement the following flow:

1.  **Capture:** Synchronize and retrieve aligned RGB and Depth frames from the Intel RealSense D435i[cite: 25].
2.  **Preprocess:** Resize and normalize the RGB image array specifically for the YOLOv8n network requirements[cite: 25].
3.  **Inference:** Pass the processed image through the YOLOv8n backbone and detection head to predict bounding boxes, object classes, and confidence scores[cite: 25].
4.  **Filter:** Execute Non-Maximum Suppression (NMS) to eliminate duplicate overlapping boxes, then apply a strict Confidence Threshold filter to discard low-probability detections[cite: 25].
5.  **Associate Depth:** Retrieve the corresponding depth data from the depth frame using the filtered bounding box coordinates[cite: 25].
6.  **Publish Detections:** Output the finalized detection data to the ROS 2 network for the controls and mapping modules[cite: 25].

---

## 2. Hardware Acceleration & Model Optimization
To meet the system's 10 Hz minimum processing requirement without thermal throttling or overloading the CPU, inference must be heavily optimized.

*   **Model:** YOLOv8n (nano).
*   **Target Hardware:** NVIDIA Jetson Xavier NX GPU[cite: 25].
*   **Execution Libraries:** The YOLOv8n model must explicitly execute using both **CUDA acceleration** and **TensorRT optimization libraries**[cite: 25]. Ensure the Python/C++ nodes load the `.engine` (TensorRT) format, not raw PyTorch weights.

---

## 3. Depth Association Strategy (Critical Requirement)
Do not use center-point sampling or LiDAR cross-validation for the depth calculation of the ore piles. 

*   **Average Depth Calculation:** To calculate the distance to an ore pile, the module must extract the depth values for all pixels within the detected bounding box and compute their overall average[cite: 26].
*   **Noise Reduction Rationale:** Calculating the average depth across the entire region defined by the bounding box significantly reduces variance caused by measurement noise, yielding a more accurate distance result on irregular bulk materials[cite: 26].
*   **GPU Offloading:** Because calculating the average depth across thousands of pixels is highly CPU-intensive, this mathematical operation must be accelerated directly on the Jetson Xavier NX GPU[cite: 26]. Write custom CUDA kernels or utilize GPU-accelerated OpenCV/CuPy functions to perform this averaging so multiple calculations can run simultaneously[cite: 26].

---

## 4. Edge and Pit Detection (Reflex Safety Module)
The vision system is responsible for hardware safety interlocks to prevent the vehicle from driving into hazardous terrain drops or steep inclines.

*   **Ground Distance Monitoring:** Configure the Intel RealSense depth camera to continuously measure the distance to the ground immediately in front of the robot's tracks[cite: 27].
*   **Hazard Trigger Logic:** On flat ground, this distance remains constant. Program the node to detect sudden changes in this measured distance, which indicates the presence of a pit or an edge[cite: 27].
*   **Integration:** Feed this specific depth data directly into the safety/reflex module[cite: 27]. If the threshold is breached, the reflex module must bypass the Nav2 stack and immediately command a vehicle halt or speed reduction[cite: 27].

---

## 5. Standardized ROS 2 Output Format
The perception module must publish a standardized custom ROS 2 message.

**Task:** Generate a custom `.msg` file (e.g., `TargetDetection.msg`) containing exactly the following fields[cite: 25]:
*   `string class_name`: The identified object category (e.g., "ore_pile", "hazard").
*   `int32[4] bounding_box`: The 2D pixel coordinates of the detection (e.g., [x_min, y_min, x_max, y_max]).
*   `float32 distance`: The calculated average depth to the object.
*   `float32 confidence`: The probability score of the detection.

Publish an array of these messages (e.g., `TargetDetectionArray.msg`) to the `/perception/detections` topic.

---

## 6. Implementation Deliverables Required from AI
Please generate the following based on the above spec:
1.  The custom ROS 2 `msg` definitions (`TargetDetection.msg`, `TargetDetectionArray.msg`).
2.  The complete Python or C++ ROS 2 node that implements the pipeline (Capture $\rightarrow$ Preprocess $\rightarrow$ TensorRT Inference $\rightarrow$ NMS $\rightarrow$ GPU-Accelerated Average Depth $\rightarrow$ Publish).
3.  The specific safety node snippet that monitors the front-facing ground distance and publishes to a `/safety/edge_detected` boolean topic.