// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from loader_interfaces:msg/TargetDetection.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "loader_interfaces/msg/target_detection.h"


#ifndef LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION__STRUCT_H_
#define LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

// Include directives for member types
// Member 'class_name'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/TargetDetection in the package loader_interfaces.
/**
  * Identified object category (e.g., "ore_pile", "hazard", "hopper_intake")
 */
typedef struct loader_interfaces__msg__TargetDetection
{
  rosidl_runtime_c__String class_name;
  /// 2D pixel coordinates of the detection: [x_min, y_min, x_max, y_max]
  int32_t bounding_box[4];
  /// Calculated average depth across the bounding box (in meters)
  float distance;
  /// Detection probability / confidence score
  float confidence;
} loader_interfaces__msg__TargetDetection;

// Struct for a sequence of loader_interfaces__msg__TargetDetection.
typedef struct loader_interfaces__msg__TargetDetection__Sequence
{
  loader_interfaces__msg__TargetDetection * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} loader_interfaces__msg__TargetDetection__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION__STRUCT_H_
