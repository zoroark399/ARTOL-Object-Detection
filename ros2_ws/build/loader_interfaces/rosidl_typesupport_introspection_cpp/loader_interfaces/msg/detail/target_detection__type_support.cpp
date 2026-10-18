// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from loader_interfaces:msg/TargetDetection.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "loader_interfaces/msg/detail/target_detection__functions.h"
#include "loader_interfaces/msg/detail/target_detection__struct.hpp"
#include "rosidl_typesupport_introspection_cpp/field_types.hpp"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace loader_interfaces
{

namespace msg
{

namespace rosidl_typesupport_introspection_cpp
{

void TargetDetection_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) loader_interfaces::msg::TargetDetection(_init);
}

void TargetDetection_fini_function(void * message_memory)
{
  auto typed_message = static_cast<loader_interfaces::msg::TargetDetection *>(message_memory);
  typed_message->~TargetDetection();
}

size_t size_function__TargetDetection__bounding_box(const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * get_const_function__TargetDetection__bounding_box(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<int32_t, 4> *>(untyped_member);
  return &member[index];
}

void * get_function__TargetDetection__bounding_box(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<int32_t, 4> *>(untyped_member);
  return &member[index];
}

void fetch_function__TargetDetection__bounding_box(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const int32_t *>(
    get_const_function__TargetDetection__bounding_box(untyped_member, index));
  auto & value = *reinterpret_cast<int32_t *>(untyped_value);
  value = item;
}

void assign_function__TargetDetection__bounding_box(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<int32_t *>(
    get_function__TargetDetection__bounding_box(untyped_member, index));
  const auto & value = *reinterpret_cast<const int32_t *>(untyped_value);
  item = value;
}


static const ::rosidl_typesupport_introspection_cpp::MessageMember TargetDetection_message_member_array[4] = {
  {
    "class_name",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(loader_interfaces::msg::TargetDetection, class_name),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr,  // resize(index) function pointer
    false  // is_rosidl_buffer
  },
  {
    "bounding_box",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(loader_interfaces::msg::TargetDetection, bounding_box),  // bytes offset in struct
    nullptr,  // default value
    size_function__TargetDetection__bounding_box,  // size() function pointer
    get_const_function__TargetDetection__bounding_box,  // get_const(index) function pointer
    get_function__TargetDetection__bounding_box,  // get(index) function pointer
    fetch_function__TargetDetection__bounding_box,  // fetch(index, &value) function pointer
    assign_function__TargetDetection__bounding_box,  // assign(index, value) function pointer
    nullptr,  // resize(index) function pointer
    false  // is_rosidl_buffer
  },
  {
    "distance",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(loader_interfaces::msg::TargetDetection, distance),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr,  // resize(index) function pointer
    false  // is_rosidl_buffer
  },
  {
    "confidence",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(loader_interfaces::msg::TargetDetection, confidence),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr,  // resize(index) function pointer
    false  // is_rosidl_buffer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers TargetDetection_message_members = {
  "loader_interfaces::msg",  // message namespace
  "TargetDetection",  // message name
  4,  // number of fields
  sizeof(loader_interfaces::msg::TargetDetection),
  false,  // has_any_key_member_
  TargetDetection_message_member_array,  // message members
  TargetDetection_init_function,  // function to initialize message memory (memory has to be allocated)
  TargetDetection_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t TargetDetection_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &TargetDetection_message_members,
  get_message_typesupport_handle_function,
  &loader_interfaces__msg__TargetDetection__get_type_hash,
  &loader_interfaces__msg__TargetDetection__get_type_description,
  &loader_interfaces__msg__TargetDetection__get_type_description_sources,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace loader_interfaces


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<loader_interfaces::msg::TargetDetection>()
{
  return &::loader_interfaces::msg::rosidl_typesupport_introspection_cpp::TargetDetection_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, loader_interfaces, msg, TargetDetection)() {
  return &::loader_interfaces::msg::rosidl_typesupport_introspection_cpp::TargetDetection_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
