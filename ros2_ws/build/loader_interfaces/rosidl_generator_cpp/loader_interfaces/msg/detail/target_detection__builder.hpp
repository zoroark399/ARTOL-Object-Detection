// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from loader_interfaces:msg/TargetDetection.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "loader_interfaces/msg/target_detection.hpp"


#ifndef LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION__BUILDER_HPP_
#define LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "loader_interfaces/msg/detail/target_detection__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace loader_interfaces
{

namespace msg
{

namespace builder
{

class Init_TargetDetection_confidence
{
public:
  explicit Init_TargetDetection_confidence(::loader_interfaces::msg::TargetDetection & msg)
  : msg_(msg)
  {}
  ::loader_interfaces::msg::TargetDetection confidence(::loader_interfaces::msg::TargetDetection::_confidence_type arg)
  {
    msg_.confidence = std::move(arg);
    return std::move(msg_);
  }

private:
  ::loader_interfaces::msg::TargetDetection msg_;
};

class Init_TargetDetection_distance
{
public:
  explicit Init_TargetDetection_distance(::loader_interfaces::msg::TargetDetection & msg)
  : msg_(msg)
  {}
  Init_TargetDetection_confidence distance(::loader_interfaces::msg::TargetDetection::_distance_type arg)
  {
    msg_.distance = std::move(arg);
    return Init_TargetDetection_confidence(msg_);
  }

private:
  ::loader_interfaces::msg::TargetDetection msg_;
};

class Init_TargetDetection_bounding_box
{
public:
  explicit Init_TargetDetection_bounding_box(::loader_interfaces::msg::TargetDetection & msg)
  : msg_(msg)
  {}
  Init_TargetDetection_distance bounding_box(::loader_interfaces::msg::TargetDetection::_bounding_box_type arg)
  {
    msg_.bounding_box = std::move(arg);
    return Init_TargetDetection_distance(msg_);
  }

private:
  ::loader_interfaces::msg::TargetDetection msg_;
};

class Init_TargetDetection_class_name
{
public:
  Init_TargetDetection_class_name()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_TargetDetection_bounding_box class_name(::loader_interfaces::msg::TargetDetection::_class_name_type arg)
  {
    msg_.class_name = std::move(arg);
    return Init_TargetDetection_bounding_box(msg_);
  }

private:
  ::loader_interfaces::msg::TargetDetection msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::loader_interfaces::msg::TargetDetection>()
{
  return loader_interfaces::msg::builder::Init_TargetDetection_class_name();
}

}  // namespace loader_interfaces

#endif  // LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION__BUILDER_HPP_
