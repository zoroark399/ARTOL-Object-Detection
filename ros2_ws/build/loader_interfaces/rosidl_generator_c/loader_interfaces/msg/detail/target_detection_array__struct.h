// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from loader_interfaces:msg/TargetDetectionArray.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "loader_interfaces/msg/target_detection_array.h"


#ifndef LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__STRUCT_H_
#define LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'detections'
#include "loader_interfaces/msg/detail/target_detection__struct.h"

/// Struct defined in msg/TargetDetectionArray in the package loader_interfaces.
typedef struct loader_interfaces__msg__TargetDetectionArray
{
  std_msgs__msg__Header header;
  loader_interfaces__msg__TargetDetection__Sequence detections;
} loader_interfaces__msg__TargetDetectionArray;

// Struct for a sequence of loader_interfaces__msg__TargetDetectionArray.
typedef struct loader_interfaces__msg__TargetDetectionArray__Sequence
{
  loader_interfaces__msg__TargetDetectionArray * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} loader_interfaces__msg__TargetDetectionArray__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__STRUCT_H_
