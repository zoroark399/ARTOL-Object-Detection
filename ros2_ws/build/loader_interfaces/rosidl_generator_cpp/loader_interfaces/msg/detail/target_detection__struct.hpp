// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from loader_interfaces:msg/TargetDetection.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "loader_interfaces/msg/target_detection.hpp"


#ifndef LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION__STRUCT_HPP_
#define LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_buffer/buffer.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__loader_interfaces__msg__TargetDetection __attribute__((deprecated))
#else
# define DEPRECATED__loader_interfaces__msg__TargetDetection __declspec(deprecated)
#endif

namespace loader_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct TargetDetection_
{
  using Type = TargetDetection_<ContainerAllocator>;

  explicit TargetDetection_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->class_name = "";
      std::fill(this->bounding_box.begin(), this->bounding_box.end(), 0l);
      this->distance = 0.0f;
      this->confidence = 0.0f;
    }
  }

  explicit TargetDetection_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : class_name(_alloc),
    bounding_box(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->class_name = "";
      std::fill(this->bounding_box.begin(), this->bounding_box.end(), 0l);
      this->distance = 0.0f;
      this->confidence = 0.0f;
    }
  }

  // field types and members
  using _class_name_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _class_name_type class_name;
  using _bounding_box_type =
    std::array<int32_t, 4>;
  _bounding_box_type bounding_box;
  using _distance_type =
    float;
  _distance_type distance;
  using _confidence_type =
    float;
  _confidence_type confidence;

  // setters for named parameter idiom
  Type & set__class_name(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->class_name = _arg;
    return *this;
  }
  Type & set__bounding_box(
    const std::array<int32_t, 4> & _arg)
  {
    this->bounding_box = _arg;
    return *this;
  }
  Type & set__distance(
    const float & _arg)
  {
    this->distance = _arg;
    return *this;
  }
  Type & set__confidence(
    const float & _arg)
  {
    this->confidence = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    loader_interfaces::msg::TargetDetection_<ContainerAllocator> *;
  using ConstRawPtr =
    const loader_interfaces::msg::TargetDetection_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<loader_interfaces::msg::TargetDetection_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<loader_interfaces::msg::TargetDetection_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      loader_interfaces::msg::TargetDetection_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<loader_interfaces::msg::TargetDetection_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      loader_interfaces::msg::TargetDetection_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<loader_interfaces::msg::TargetDetection_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<loader_interfaces::msg::TargetDetection_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<loader_interfaces::msg::TargetDetection_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__loader_interfaces__msg__TargetDetection
    std::shared_ptr<loader_interfaces::msg::TargetDetection_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__loader_interfaces__msg__TargetDetection
    std::shared_ptr<loader_interfaces::msg::TargetDetection_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const TargetDetection_ & other) const
  {
    if (this->class_name != other.class_name) {
      return false;
    }
    if (this->bounding_box != other.bounding_box) {
      return false;
    }
    if (this->distance != other.distance) {
      return false;
    }
    if (this->confidence != other.confidence) {
      return false;
    }
    return true;
  }
  bool operator!=(const TargetDetection_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct TargetDetection_

// alias to use template instance with default allocator
using TargetDetection =
  loader_interfaces::msg::TargetDetection_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace loader_interfaces

#endif  // LOADER_INTERFACES__MSG__DETAIL__TARGET_DETECTION__STRUCT_HPP_
