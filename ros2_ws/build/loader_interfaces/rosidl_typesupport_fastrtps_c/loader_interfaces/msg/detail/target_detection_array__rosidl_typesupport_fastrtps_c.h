// generated from rosidl_typesupport_fastrtps_c/resource/idl__rosidl_typesupport_fastrtps_c.h.em
// with input from loader_interfaces:msg/TargetDetectionArray.idl
// generated code does not contain a copyright notice
#ifndef LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_
#define LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_


#include <stddef.h>
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_interface/macros.h"
#include "loader_interfaces/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "loader_interfaces/msg/detail/target_detection_array__struct.h"
#include "fastcdr/Cdr.h"

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
bool cdr_serialize_loader_interfaces__msg__TargetDetectionArray(
  const loader_interfaces__msg__TargetDetectionArray * ros_message,
  eprosima::fastcdr::Cdr & cdr);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
bool cdr_deserialize_loader_interfaces__msg__TargetDetectionArray(
  eprosima::fastcdr::Cdr &,
  loader_interfaces__msg__TargetDetectionArray * ros_message);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
size_t get_serialized_size_loader_interfaces__msg__TargetDetectionArray(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
size_t max_serialized_size_loader_interfaces__msg__TargetDetectionArray(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
bool cdr_serialize_key_loader_interfaces__msg__TargetDetectionArray(
  const loader_interfaces__msg__TargetDetectionArray * ros_message,
  eprosima::fastcdr::Cdr & cdr);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
size_t get_serialized_size_key_loader_interfaces__msg__TargetDetectionArray(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
size_t max_serialized_size_key_loader_interfaces__msg__TargetDetectionArray(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
bool has_buffer_fields_loader_interfaces__msg__TargetDetectionArray();

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, loader_interfaces, msg, TargetDetectionArray)();

#ifdef __cplusplus
}
#endif

#endif  // LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_
