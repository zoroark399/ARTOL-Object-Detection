// generated from rosidl_typesupport_fastrtps_c/resource/idl__type_support_c.cpp.em
// with input from loader_interfaces:msg/TargetDetection.idl
// generated code does not contain a copyright notice
#include "loader_interfaces/msg/detail/target_detection__rosidl_typesupport_fastrtps_c.h"


#include <cassert>
#include <cstddef>
#include <limits>
#include <string>
#include "rosidl_typesupport_fastrtps_c/identifier.h"
#include "rosidl_typesupport_fastrtps_c/serialization_helpers.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "loader_interfaces/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "loader_interfaces/msg/detail/target_detection__struct.h"
#include "loader_interfaces/msg/detail/target_detection__functions.h"
#include "fastcdr/Cdr.h"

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

// includes and forward declarations of message dependencies and their conversion functions

#if defined(__cplusplus)
extern "C"
{
#endif

#include "rosidl_runtime_c/string.h"  // class_name
#include "rosidl_runtime_c/string_functions.h"  // class_name

// forward declare type support functions


using _TargetDetection__ros_msg_type = loader_interfaces__msg__TargetDetection;


ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
bool cdr_serialize_loader_interfaces__msg__TargetDetection(
  const loader_interfaces__msg__TargetDetection * ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  // Field name: class_name
  {
    const rosidl_runtime_c__String * str = &ros_message->class_name;
    if (str->capacity == 0 || str->capacity <= str->size) {
      fprintf(stderr, "string capacity not greater than size\n");
      return false;
    }
    if (str->data[str->size] != '\0') {
      fprintf(stderr, "string not null-terminated\n");
      return false;
    }
    cdr << str->data;
  }

  // Field name: bounding_box
  {
    size_t size = 4;
    auto array_ptr = ros_message->bounding_box;
    cdr.serialize_array(array_ptr, size);
  }

  // Field name: distance
  {
    cdr << ros_message->distance;
  }

  // Field name: confidence
  {
    cdr << ros_message->confidence;
  }

  return true;
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
bool cdr_deserialize_loader_interfaces__msg__TargetDetection(
  eprosima::fastcdr::Cdr & cdr,
  loader_interfaces__msg__TargetDetection * ros_message)
{
  // Field name: class_name
  {
    std::string tmp;
    cdr >> tmp;
    if (!ros_message->class_name.data) {
      rosidl_runtime_c__String__init(&ros_message->class_name);
    }
    bool succeeded = rosidl_runtime_c__String__assign(
      &ros_message->class_name,
      tmp.c_str());
    if (!succeeded) {
      fprintf(stderr, "failed to assign string into field 'class_name'\n");
      return false;
    }
  }

  // Field name: bounding_box
  {
    size_t size = 4;
    auto array_ptr = ros_message->bounding_box;
    cdr.deserialize_array(array_ptr, size);
  }

  // Field name: distance
  {
    cdr >> ros_message->distance;
  }

  // Field name: confidence
  {
    cdr >> ros_message->confidence;
  }

  return true;
}  // NOLINT(readability/fn_size)


ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
size_t get_serialized_size_loader_interfaces__msg__TargetDetection(
  const void * untyped_ros_message,
  size_t current_alignment)
{
  const _TargetDetection__ros_msg_type * ros_message = static_cast<const _TargetDetection__ros_msg_type *>(untyped_ros_message);
  (void)ros_message;
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // Field name: class_name
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message->class_name.size + 1);

  // Field name: bounding_box
  {
    size_t array_size = 4;
    auto array_ptr = ros_message->bounding_box;
    (void)array_ptr;
    size_t item_size = sizeof(array_ptr[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Field name: distance
  {
    size_t item_size = sizeof(ros_message->distance);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Field name: confidence
  {
    size_t item_size = sizeof(ros_message->confidence);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  return current_alignment - initial_alignment;
}


ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
size_t max_serialized_size_loader_interfaces__msg__TargetDetection(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  size_t last_member_size = 0;
  (void)last_member_size;
  (void)padding;
  (void)wchar_size;

  full_bounded = true;
  is_plain = true;

  // Field name: class_name
  {
    size_t array_size = 1;
    full_bounded = false;
    is_plain = false;
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        1;
    }
  }

  // Field name: bounding_box
  {
    size_t array_size = 4;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Field name: distance
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Field name: confidence
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }


  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = loader_interfaces__msg__TargetDetection;
    is_plain =
      (
      offsetof(DataType, confidence) +
      last_member_size
      ) == ret_val;
  }
  return ret_val;
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
bool cdr_serialize_key_loader_interfaces__msg__TargetDetection(
  const loader_interfaces__msg__TargetDetection * ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  // Field name: class_name
  {
    const rosidl_runtime_c__String * str = &ros_message->class_name;
    if (str->capacity == 0 || str->capacity <= str->size) {
      fprintf(stderr, "string capacity not greater than size\n");
      return false;
    }
    if (str->data[str->size] != '\0') {
      fprintf(stderr, "string not null-terminated\n");
      return false;
    }
    cdr << str->data;
  }

  // Field name: bounding_box
  {
    size_t size = 4;
    auto array_ptr = ros_message->bounding_box;
    cdr.serialize_array(array_ptr, size);
  }

  // Field name: distance
  {
    cdr << ros_message->distance;
  }

  // Field name: confidence
  {
    cdr << ros_message->confidence;
  }

  return true;
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
size_t get_serialized_size_key_loader_interfaces__msg__TargetDetection(
  const void * untyped_ros_message,
  size_t current_alignment)
{
  const _TargetDetection__ros_msg_type * ros_message = static_cast<const _TargetDetection__ros_msg_type *>(untyped_ros_message);
  (void)ros_message;

  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // Field name: class_name
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message->class_name.size + 1);

  // Field name: bounding_box
  {
    size_t array_size = 4;
    auto array_ptr = ros_message->bounding_box;
    (void)array_ptr;
    size_t item_size = sizeof(array_ptr[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Field name: distance
  {
    size_t item_size = sizeof(ros_message->distance);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Field name: confidence
  {
    size_t item_size = sizeof(ros_message->confidence);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  return current_alignment - initial_alignment;
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
size_t max_serialized_size_key_loader_interfaces__msg__TargetDetection(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  size_t last_member_size = 0;
  (void)last_member_size;
  (void)padding;
  (void)wchar_size;

  full_bounded = true;
  is_plain = true;
  // Field name: class_name
  {
    size_t array_size = 1;
    full_bounded = false;
    is_plain = false;
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        1;
    }
  }

  // Field name: bounding_box
  {
    size_t array_size = 4;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Field name: distance
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Field name: confidence
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = loader_interfaces__msg__TargetDetection;
    is_plain =
      (
      offsetof(DataType, confidence) +
      last_member_size
      ) == ret_val;
  }
  return ret_val;
}


static bool _TargetDetection__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  const loader_interfaces__msg__TargetDetection * ros_message = static_cast<const loader_interfaces__msg__TargetDetection *>(untyped_ros_message);
  (void)ros_message;
  return cdr_serialize_loader_interfaces__msg__TargetDetection(ros_message, cdr);
}

static bool _TargetDetection__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  loader_interfaces__msg__TargetDetection * ros_message = static_cast<loader_interfaces__msg__TargetDetection *>(untyped_ros_message);
  (void)ros_message;
  return cdr_deserialize_loader_interfaces__msg__TargetDetection(cdr, ros_message);
}

static uint32_t _TargetDetection__get_serialized_size(const void * untyped_ros_message)
{
  return static_cast<uint32_t>(
    get_serialized_size_loader_interfaces__msg__TargetDetection(
      untyped_ros_message, 0));
}

static size_t _TargetDetection__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_loader_interfaces__msg__TargetDetection(
    full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
bool cdr_serialize_with_endpoint_loader_interfaces__msg__TargetDetection(
  const loader_interfaces__msg__TargetDetection * ros_message,
  eprosima::fastcdr::Cdr & cdr,
  const rmw_topic_endpoint_info_t & endpoint_info,
  const rosidl_typesupport_fastrtps_cpp::BufferSerializationContext & serialization_context)
{
  (void)ros_message;
  (void)endpoint_info;
  (void)serialization_context;
  // Field name: class_name
  {
    const rosidl_runtime_c__String * str = &ros_message->class_name;
    if (str->capacity == 0 || str->capacity <= str->size) {
      fprintf(stderr, "string capacity not greater than size\n");
      return false;
    }
    if (str->data[str->size] != '\0') {
      fprintf(stderr, "string not null-terminated\n");
      return false;
    }
    cdr << str->data;
  }

  // Field name: bounding_box
  {
    size_t size = 4;
    auto array_ptr = ros_message->bounding_box;
    cdr.serialize_array(array_ptr, size);
  }

  // Field name: distance
  {
    cdr << ros_message->distance;
  }

  // Field name: confidence
  {
    cdr << ros_message->confidence;
  }

  return true;
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
bool cdr_deserialize_with_endpoint_loader_interfaces__msg__TargetDetection(
  eprosima::fastcdr::Cdr & cdr,
  loader_interfaces__msg__TargetDetection * ros_message,
  const rmw_topic_endpoint_info_t & endpoint_info,
  const rosidl_typesupport_fastrtps_cpp::BufferSerializationContext & serialization_context)
{
  (void)ros_message;
  (void)endpoint_info;
  (void)serialization_context;
  // Field name: class_name
  {
    std::string tmp;
    cdr >> tmp;
    if (!ros_message->class_name.data) {
      rosidl_runtime_c__String__init(&ros_message->class_name);
    }
    bool succeeded = rosidl_runtime_c__String__assign(
      &ros_message->class_name,
      tmp.c_str());
    if (!succeeded) {
      fprintf(stderr, "failed to assign string into field 'class_name'\n");
      return false;
    }
  }

  // Field name: bounding_box
  {
    size_t size = 4;
    auto array_ptr = ros_message->bounding_box;
    cdr.deserialize_array(array_ptr, size);
  }

  // Field name: distance
  {
    cdr >> ros_message->distance;
  }

  // Field name: confidence
  {
    cdr >> ros_message->confidence;
  }

  return true;
}  // NOLINT(readability/fn_size)

static bool _TargetDetection__cdr_serialize_with_endpoint(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr,
  const rmw_topic_endpoint_info_t & endpoint_info,
  const rosidl_typesupport_fastrtps_cpp::BufferSerializationContext & serialization_context)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  const loader_interfaces__msg__TargetDetection * ros_message =
    static_cast<const loader_interfaces__msg__TargetDetection *>(untyped_ros_message);
  return cdr_serialize_with_endpoint_loader_interfaces__msg__TargetDetection(
    ros_message, cdr, endpoint_info, serialization_context);
}

static bool _TargetDetection__cdr_deserialize_with_endpoint(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message,
  const rmw_topic_endpoint_info_t & endpoint_info,
  const rosidl_typesupport_fastrtps_cpp::BufferSerializationContext & serialization_context)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  loader_interfaces__msg__TargetDetection * ros_message =
    static_cast<loader_interfaces__msg__TargetDetection *>(untyped_ros_message);
  return cdr_deserialize_with_endpoint_loader_interfaces__msg__TargetDetection(
    cdr, ros_message, endpoint_info, serialization_context);
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_loader_interfaces
bool has_buffer_fields_loader_interfaces__msg__TargetDetection()
{
  return
    false;
}

static message_type_support_callbacks_t __callbacks_TargetDetection = {
  "loader_interfaces::msg",
  "TargetDetection",
  _TargetDetection__cdr_serialize,
  _TargetDetection__cdr_deserialize,
  _TargetDetection__get_serialized_size,
  _TargetDetection__max_serialized_size,
  nullptr,
  has_buffer_fields_loader_interfaces__msg__TargetDetection(),
  _TargetDetection__cdr_serialize_with_endpoint,
  _TargetDetection__cdr_deserialize_with_endpoint
};

static rosidl_message_type_support_t _TargetDetection__type_support = {
  rosidl_typesupport_fastrtps_c__identifier,
  &__callbacks_TargetDetection,
  get_message_typesupport_handle_function,
  &loader_interfaces__msg__TargetDetection__get_type_hash,
  &loader_interfaces__msg__TargetDetection__get_type_description,
  &loader_interfaces__msg__TargetDetection__get_type_description_sources,
};

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, loader_interfaces, msg, TargetDetection)() {
  return &_TargetDetection__type_support;
}

#if defined(__cplusplus)
}
#endif
