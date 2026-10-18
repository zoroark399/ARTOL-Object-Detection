// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from loader_interfaces:msg/TargetDetectionArray.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "loader_interfaces/msg/target_detection_array.hpp"


#ifndef LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__STRUCT_HPP_
#define LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_buffer/buffer.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"
// Member 'detections'
#include "loader_interfaces/msg/detail/target_detection__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__loader_interfaces__msg__TargetDetectionArray __attribute__((deprecated))
#else
# define DEPRECATED__loader_interfaces__msg__TargetDetectionArray __declspec(deprecated)
#endif

namespace loader_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct TargetDetectionArray_
{
  using Type = TargetDetectionArray_<ContainerAllocator>;

  explicit TargetDetectionArray_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    (void)_init;
  }

  explicit TargetDetectionArray_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _detections_type =
    std::vector<loader_interfaces::msg::TargetDetection_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<loader_interfaces::msg::TargetDetection_<ContainerAllocator>>>;
  _detections_type detections;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__detections(
    const std::vector<loader_interfaces::msg::TargetDetection_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<loader_interfaces::msg::TargetDetection_<ContainerAllocator>>> & _arg)
  {
    this->detections = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    loader_interfaces::msg::TargetDetectionArray_<ContainerAllocator> *;
  using ConstRawPtr =
    const loader_interfaces::msg::TargetDetectionArray_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<loader_interfaces::msg::TargetDetectionArray_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<loader_interfaces::msg::TargetDetectionArray_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      loader_interfaces::msg::TargetDetectionArray_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<loader_interfaces::msg::TargetDetectionArray_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      loader_interfaces::msg::TargetDetectionArray_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<loader_interfaces::msg::TargetDetectionArray_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<loader_interfaces::msg::TargetDetectionArray_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<loader_interfaces::msg::TargetDetectionArray_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__loader_interfaces__msg__TargetDetectionArray
    std::shared_ptr<loader_interfaces::msg::TargetDetectionArray_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__loader_interfaces__msg__TargetDetectionArray
    std::shared_ptr<loader_interfaces::msg::TargetDetectionArray_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const TargetDetectionArray_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->detections != other.detections) {
      return false;
    }
    return true;
  }
  bool operator!=(const TargetDetectionArray_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct TargetDetectionArray_

// alias to use template instance with default allocator
using TargetDetectionArray =
  loader_interfaces::msg::TargetDetectionArray_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace loader_interfaces

#endif  // LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION_ARRAY__STRUCT_HPP_
