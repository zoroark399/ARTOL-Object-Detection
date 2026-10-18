// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from loader_interfaces:msg/TargetDetectionArray.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "loader_interfaces/msg/target_detection_array.hpp"


#ifndef LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__TRAITS_HPP_
#define LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__TRAITS_HPP_

#include <stdint.h>

#include <array>
#include <cstddef>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

#include "loader_interfaces/msg/detail/target_detection_array__struct.hpp"
#include "rosidl_runtime_cpp/buffer__traits.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"
// Member 'detections'
#include "loader_interfaces/msg/detail/target_detection__traits.hpp"

namespace loader_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const TargetDetectionArray & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: detections
  {
    if (msg.detections.size() == 0) {
      out << "detections: []";
    } else {
      out << "detections: [";
      size_t pending_items = msg.detections.size();
      for (auto item : msg.detections) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const TargetDetectionArray & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header:\n";
    to_block_style_yaml(msg.header, out, indentation + 2);
  }

  // member: detections
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.detections.size() == 0) {
      out << "detections: []\n";
    } else {
      out << "detections:\n";
      for (auto item : msg.detections) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const TargetDetectionArray & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

template<typename T, std::enable_if_t<std::is_same_v<std::decay_t<T>, loader_interfaces::msg::TargetDetectionArray>, int> = 0>
constexpr auto as_tuple_ref(T && msg)
{
  return std::forward_as_tuple(
    std::forward<T>(msg).header,
    std::forward<T>(msg).detections);
}

}  // namespace msg

}  // namespace loader_interfaces

namespace rosidl_generator_traits
{

template<>
constexpr const char * data_type<loader_interfaces::msg::TargetDetectionArray>()
{
  return "loader_interfaces::msg::TargetDetectionArray";
}

template<>
constexpr const char * name<loader_interfaces::msg::TargetDetectionArray>()
{
  return "loader_interfaces/msg/TargetDetectionArray";
}

template<>
struct has_fixed_size<loader_interfaces::msg::TargetDetectionArray>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<loader_interfaces::msg::TargetDetectionArray>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<loader_interfaces::msg::TargetDetectionArray>
  : std::true_type {};

template<>
struct MessageTraits<loader_interfaces::msg::TargetDetectionArray>
{
  static constexpr std::size_t member_count = 2;
  static constexpr std::array<std::string_view, member_count> member_names = {
    "header",
    "detections",
  };
};

}  // namespace rosidl_generator_traits

#endif  // LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__TRAITS_HPP_
