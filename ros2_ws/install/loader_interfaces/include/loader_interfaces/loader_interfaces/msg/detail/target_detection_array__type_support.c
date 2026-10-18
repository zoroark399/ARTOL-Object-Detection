// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from loader_interfaces:msg/TargetDetectionArray.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "loader_interfaces/msg/detail/target_detection_array__rosidl_typesupport_introspection_c.h"
#include "loader_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "loader_interfaces/msg/detail/target_detection_array__functions.h"
#include "loader_interfaces/msg/detail/target_detection_array__struct.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/header.h"
// Member `header`
#include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"
// Member `detections`
#include "loader_interfaces/msg/target_detection.h"
// Member `detections`
#include "loader_interfaces/msg/detail/target_detection__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__TargetDetectionArray_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  loader_interfaces__msg__TargetDetectionArray__init(message_memory);
}

void loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__TargetDetectionArray_fini_function(void * message_memory)
{
  loader_interfaces__msg__TargetDetectionArray__fini(message_memory);
}

size_t loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__size_function__TargetDetectionArray__detections(
  const void * untyped_member)
{
  const loader_interfaces__msg__TargetDetection__Sequence * member =
    (const loader_interfaces__msg__TargetDetection__Sequence *)(untyped_member);
  return member->size;
}

const void * loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__get_const_function__TargetDetectionArray__detections(
  const void * untyped_member, size_t index)
{
  const loader_interfaces__msg__TargetDetection__Sequence * member =
    (const loader_interfaces__msg__TargetDetection__Sequence *)(untyped_member);
  return &member->data[index];
}

void * loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__get_function__TargetDetectionArray__detections(
  void * untyped_member, size_t index)
{
  loader_interfaces__msg__TargetDetection__Sequence * member =
    (loader_interfaces__msg__TargetDetection__Sequence *)(untyped_member);
  return &member->data[index];
}

void loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__fetch_function__TargetDetectionArray__detections(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const loader_interfaces__msg__TargetDetection * item =
    ((const loader_interfaces__msg__TargetDetection *)
    loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__get_const_function__TargetDetectionArray__detections(untyped_member, index));
  loader_interfaces__msg__TargetDetection * value =
    (loader_interfaces__msg__TargetDetection *)(untyped_value);
  *value = *item;
}

void loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__assign_function__TargetDetectionArray__detections(
  void * untyped_member, size_t index, const void * untyped_value)
{
  loader_interfaces__msg__TargetDetection * item =
    ((loader_interfaces__msg__TargetDetection *)
    loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__get_function__TargetDetectionArray__detections(untyped_member, index));
  const loader_interfaces__msg__TargetDetection * value =
    (const loader_interfaces__msg__TargetDetection *)(untyped_value);
  *item = *value;
}

bool loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__resize_function__TargetDetectionArray__detections(
  void * untyped_member, size_t size)
{
  loader_interfaces__msg__TargetDetection__Sequence * member =
    (loader_interfaces__msg__TargetDetection__Sequence *)(untyped_member);
  loader_interfaces__msg__TargetDetection__Sequence__fini(member);
  return loader_interfaces__msg__TargetDetection__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__TargetDetectionArray_message_member_array[2] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(loader_interfaces__msg__TargetDetectionArray, header),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL,  // resize(index) function pointer
    false  // is_rosidl_buffer
  },
  {
    "detections",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is key
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(loader_interfaces__msg__TargetDetectionArray, detections),  // bytes offset in struct
    NULL,  // default value
    loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__size_function__TargetDetectionArray__detections,  // size() function pointer
    loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__get_const_function__TargetDetectionArray__detections,  // get_const(index) function pointer
    loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__get_function__TargetDetectionArray__detections,  // get(index) function pointer
    loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__fetch_function__TargetDetectionArray__detections,  // fetch(index, &value) function pointer
    loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__assign_function__TargetDetectionArray__detections,  // assign(index, value) function pointer
    loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__resize_function__TargetDetectionArray__detections,  // resize(index) function pointer
    false  // is_rosidl_buffer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__TargetDetectionArray_message_members = {
  "loader_interfaces__msg",  // message namespace
  "TargetDetectionArray",  // message name
  2,  // number of fields
  sizeof(loader_interfaces__msg__TargetDetectionArray),
  false,  // has_any_key_member_
  loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__TargetDetectionArray_message_member_array,  // message members
  loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__TargetDetectionArray_init_function,  // function to initialize message memory (memory has to be allocated)
  loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__TargetDetectionArray_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__TargetDetectionArray_message_type_support_handle = {
  0,
  &loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__TargetDetectionArray_message_members,
  get_message_typesupport_handle_function,
  &loader_interfaces__msg__TargetDetectionArray__get_type_hash,
  &loader_interfaces__msg__TargetDetectionArray__get_type_description,
  &loader_interfaces__msg__TargetDetectionArray__get_type_description_sources,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_loader_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, loader_interfaces, msg, TargetDetectionArray)() {
  loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__TargetDetectionArray_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__TargetDetectionArray_message_member_array[1].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, loader_interfaces, msg, TargetDetection)();
  if (!loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__TargetDetectionArray_message_type_support_handle.typesupport_identifier) {
    loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__TargetDetectionArray_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &loader_interfaces__msg__TargetDetectionArray__rosidl_typesupport_introspection_c__TargetDetectionArray_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
