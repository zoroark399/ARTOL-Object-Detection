// generated from rosidl_typesupport_fastrtps_cpp/resource/idl__rosidl_typesupport_fastrtps_cpp.hpp.em
// with input from loader_interfaces:msg/TargetDetectionArray.idl
// generated code does not contain a copyright notice

#ifndef LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
#define LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_

#include <cstddef>
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_interface/macros.h"
#include "loader_interfaces/msg/rosidl_typesupport_fastrtps_cpp__visibility_control.h"
#include "loader_interfaces/msg/detail/target_detection_array__struct.hpp"

#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-parameter"
# ifdef __clang__
#  pragma clang diagnostic ignored "-Wdeprecated-register"
#  pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
# endif
#endif
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif

#include "fastcdr/Cdr.h"

namespace loader_interfaces
{

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_loader_interfaces
cdr_serialize(
  const loader_interfaces::msg::TargetDetectionArray & ros_message,
  eprosima::fastcdr::Cdr & cdr);

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_loader_interfaces
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  loader_interfaces::msg::TargetDetectionArray & ros_message);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_loader_interfaces
get_serialized_size(
  const loader_interfaces::msg::TargetDetectionArray & ros_message,
  size_t current_alignment);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_loader_interfaces
max_serialized_size_TargetDetectionArray(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_loader_interfaces
cdr_serialize_key(
  const loader_interfaces::msg::TargetDetectionArray & ros_message,
  eprosima::fastcdr::Cdr &);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_loader_interfaces
get_serialized_size_key(
  const loader_interfaces::msg::TargetDetectionArray & ros_message,
  size_t current_alignment);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_loader_interfaces
max_serialized_size_key_TargetDetectionArray(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_loader_interfaces
has_buffer_fields_TargetDetectionArray();

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace loader_interfaces

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_loader_interfaces
const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, loader_interfaces, msg, TargetDetectionArray)();

#ifdef __cplusplus
}
#endif

#endif  // LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
