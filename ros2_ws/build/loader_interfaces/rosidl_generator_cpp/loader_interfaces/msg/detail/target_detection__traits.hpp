// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from loader_interfaces:msg/TargetDetection.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "loader_interfaces/msg/target_detection.hpp"


#ifndef LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION__TRAITS_HPP_
#define LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION__TRAITS_HPP_

#include <stdint.h>

#include <array>
#include <cstddef>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

#include "loader_interfaces/msg/detail/target_detection__struct.hpp"
#include "rosidl_runtime_cpp/buffer__traits.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace loader_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const TargetDetection & msg,
  std::ostream & out)
{
  out << "{";
  // member: class_name
  {
    out << "class_name: ";
    rosidl_generator_traits::value_to_yaml(msg.class_name, out);
    out << ", ";
  }

  // member: bounding_box
  {
    if (msg.bounding_box.size() == 0) {
      out << "bounding_box: []";
    } else {
      out << "bounding_box: [";
      size_t pending_items = msg.bounding_box.size();
      for (auto item : msg.bounding_box) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: distance
  {
    out << "distance: ";
    rosidl_generator_traits::value_to_yaml(msg.distance, out);
    out << ", ";
  }

  // member: confidence
  {
    out << "confidence: ";
    rosidl_generator_traits::value_to_yaml(msg.confidence, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const TargetDetection & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: class_name
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "class_name: ";
    rosidl_generator_traits::value_to_yaml(msg.class_name, out);
    out << "\n";
  }

  // member: bounding_box
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.bounding_box.size() == 0) {
      out << "bounding_box: []\n";
    } else {
      out << "bounding_box:\n";
      for (auto item : msg.bounding_box) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: distance
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "distance: ";
    rosidl_generator_traits::value_to_yaml(msg.distance, out);
    out << "\n";
  }

  // member: confidence
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "confidence: ";
    rosidl_generator_traits::value_to_yaml(msg.confidence, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const TargetDetection & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

template<typename T, std::enable_if_t<std::is_same_v<std::decay_t<T>, loader_interfaces::msg::TargetDetection>, int> = 0>
constexpr auto as_tuple_ref(T && msg)
{
  return std::forward_as_tuple(
    std::forward<T>(msg).class_name,
    std::forward<T>(msg).bounding_box,
    std::forward<T>(msg).distance,
    std::forward<T>(msg).confidence);
}

}  // namespace msg

}  // namespace loader_interfaces

namespace rosidl_generator_traits
{

template<>
constexpr const char * data_type<loader_interfaces::msg::TargetDetection>()
{
  return "loader_interfaces::msg::TargetDetection";
}

template<>
constexpr const char * name<loader_interfaces::msg::TargetDetection>()
{
  return "loader_interfaces/msg/TargetDetection";
}

template<>
struct has_fixed_size<loader_interfaces::msg::TargetDetection>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<loader_interfaces::msg::TargetDetection>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<loader_interfaces::msg::TargetDetection>
  : std::true_type {};

template<>
struct MessageTraits<loader_interfaces::msg::TargetDetection>
{
  static constexpr std::size_t member_count = 4;
  static constexpr std::array<std::string_view, member_count> member_names = {
    "class_name",
    "bounding_box",
    "distance",
    "confidence",
  };
};

}  // namespace rosidl_generator_traits

#endif  // LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION__TRAITS_HPP_
