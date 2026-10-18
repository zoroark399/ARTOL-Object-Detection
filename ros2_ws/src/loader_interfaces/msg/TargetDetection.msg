# Identified object category (e.g., "ore_pile", "hazard", "hopper_intake")
string class_name

# 2D pixel coordinates of the detection: [x_min, y_min, x_max, y_max]
int32[4] bounding_box

# Calculated average depth across the bounding box (in meters)
float32 distance

# Detection probability / confidence score [0.0 - 1.0]
float32 confidence
