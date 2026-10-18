// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from loader_interfaces:msg/TargetDetection.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "loader_interfaces/msg/detail/target_detection__rosidl_typesupport_introspection_c.h"
#include "loader_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "loader_interfaces/msg/detail/target_detection__functions.h"
#include "loader_interfaces/msg/detail/target_detection__struct.h"


// Include directives for member types
// Member `class_name`
#include "rosidl_runtime_c/string_functions.h"

#ifdef __cplusplus
extern "C"
{
#endif

void loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__TargetDetection_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  loader_interfaces__msg__TargetDetection__init(message_memory);
}

void loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__TargetDetection_fini_function(void * message_memory)
{
  loader_interfaces__msg__TargetDetection__fini(message_memory);
}

size_t loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__size_function__TargetDetection__bounding_box(
  const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__get_const_function__TargetDetection__bounding_box(
  const void * untyped_member, size_t index)
{
  const int32_t * member =
    (const int32_t *)(untyped_member);
  return &member[index];
}

void * loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__get_function__TargetDetection__bounding_box(
  void * untyped_member, size_t index)
{
  int32_t * member =
    (int32_t *)(untyped_member);
  return &member[index];
}

void loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__fetch_function__TargetDetection__bounding_box(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const int32_t * item =
    ((const int32_t *)
    loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__get_const_function__TargetDetection__bounding_box(untyped_member, index));
  int32_t * value =
    (int32_t *)(untyped_value);
  *value = *item;
}

void loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__assign_function__TargetDetection__bounding_box(
  void * untyped_member, size_t index, const void * untyped_value)
{
  int32_t * item =
    ((int32_t *)
    loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__get_function__TargetDetection__bounding_box(untyped_member, index));
  const int32_t * value =
    (const int32_t *)(untyped_value);
  *item = *value;
}

static rosidl_typesupport_introspection_c__MessageMember loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__TargetDetection_message_member_array[4] = {
  {
    "class_name",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(loader_interfaces__msg__TargetDetection, class_name),  // bytes offset in struct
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
    "bounding_box",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(loader_interfaces__msg__TargetDetection, bounding_box),  // bytes offset in struct
    NULL,  // default value
    loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__size_function__TargetDetection__bounding_box,  // size() function pointer
    loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__get_const_function__TargetDetection__bounding_box,  // get_const(index) function pointer
    loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__get_function__TargetDetection__bounding_box,  // get(index) function pointer
    loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__fetch_function__TargetDetection__bounding_box,  // fetch(index, &value) function pointer
    loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__assign_function__TargetDetection__bounding_box,  // assign(index, value) function pointer
    NULL,  // resize(index) function pointer
    false  // is_rosidl_buffer
  },
  {
    "distance",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(loader_interfaces__msg__TargetDetection, distance),  // bytes offset in struct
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
    "confidence",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(loader_interfaces__msg__TargetDetection, confidence),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL,  // resize(index) function pointer
    false  // is_rosidl_buffer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__TargetDetection_message_members = {
  "loader_interfaces__msg",  // message namespace
  "TargetDetection",  // message name
  4,  // number of fields
  sizeof(loader_interfaces__msg__TargetDetection),
  false,  // has_any_key_member_
  loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__TargetDetection_message_member_array,  // message members
  loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__TargetDetection_init_function,  // function to initialize message memory (memory has to be allocated)
  loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__TargetDetection_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__TargetDetection_message_type_support_handle = {
  0,
  &loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__TargetDetection_message_members,
  get_message_typesupport_handle_function,
  &loader_interfaces__msg__TargetDetection__get_type_hash,
  &loader_interfaces__msg__TargetDetection__get_type_description,
  &loader_interfaces__msg__TargetDetection__get_type_description_sources,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_loader_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, loader_interfaces, msg, TargetDetection)() {
  if (!loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__TargetDetection_message_type_support_handle.typesupport_identifier) {
    loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__TargetDetection_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &loader_interfaces__msg__TargetDetection__rosidl_typesupport_introspection_c__TargetDetection_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
