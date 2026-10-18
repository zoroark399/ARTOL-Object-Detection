// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from loader_interfaces:msg/TargetDetectionArray.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "loader_interfaces/msg/target_detection_array.hpp"


#ifndef LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__BUILDER_HPP_
#define LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "loader_interfaces/msg/detail/target_detection_array__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace loader_interfaces
{

namespace msg
{

namespace builder
{

class Init_TargetDetectionArray_detections
{
public:
  explicit Init_TargetDetectionArray_detections(::loader_interfaces::msg::TargetDetectionArray & msg)
  : msg_(msg)
  {}
  ::loader_interfaces::msg::TargetDetectionArray detections(::loader_interfaces::msg::TargetDetectionArray::_detections_type arg)
  {
    msg_.detections = std::move(arg);
    return std::move(msg_);
  }

private:
  ::loader_interfaces::msg::TargetDetectionArray msg_;
};

class Init_TargetDetectionArray_header
{
public:
  Init_TargetDetectionArray_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_TargetDetectionArray_detections header(::loader_interfaces::msg::TargetDetectionArray::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_TargetDetectionArray_detections(msg_);
  }

private:
  ::loader_interfaces::msg::TargetDetectionArray msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::loader_interfaces::msg::TargetDetectionArray>()
{
  return loader_interfaces::msg::builder::Init_TargetDetectionArray_header();
}

}  // namespace loader_interfaces

#endif  // LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__BUILDER_HPP_
