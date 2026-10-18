// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from loader_interfaces:msg/TargetDetectionArray.idl
// generated code does not contain a copyright notice
#include "loader_interfaces/msg/detail/target_detection_array__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `detections`
#include "loader_interfaces/msg/detail/target_detection__functions.h"

bool
loader_interfaces__msg__TargetDetectionArray__init(loader_interfaces__msg__TargetDetectionArray * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    loader_interfaces__msg__TargetDetectionArray__fini(msg);
    return false;
  }
  // detections
  if (!loader_interfaces__msg__TargetDetection__Sequence__init(&msg->detections, 0)) {
    loader_interfaces__msg__TargetDetectionArray__fini(msg);
    return false;
  }
  return true;
}

void
loader_interfaces__msg__TargetDetectionArray__fini(loader_interfaces__msg__TargetDetectionArray * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // detections
  loader_interfaces__msg__TargetDetection__Sequence__fini(&msg->detections);
}

bool
loader_interfaces__msg__TargetDetectionArray__are_equal(const loader_interfaces__msg__TargetDetectionArray * lhs, const loader_interfaces__msg__TargetDetectionArray * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header), &(rhs->header)))
  {
    return false;
  }
  // detections
  if (!loader_interfaces__msg__TargetDetection__Sequence__are_equal(
      &(lhs->detections), &(rhs->detections)))
  {
    return false;
  }
  return true;
}

bool
loader_interfaces__msg__TargetDetectionArray__copy(
  const loader_interfaces__msg__TargetDetectionArray * input,
  loader_interfaces__msg__TargetDetectionArray * output)
{
  if (!input || !output) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__copy(
      &(input->header), &(output->header)))
  {
    return false;
  }
  // detections
  if (!loader_interfaces__msg__TargetDetection__Sequence__copy(
      &(input->detections), &(output->detections)))
  {
    return false;
  }
  return true;
}

loader_interfaces__msg__TargetDetectionArray *
loader_interfaces__msg__TargetDetectionArray__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  loader_interfaces__msg__TargetDetectionArray * msg = (loader_interfaces__msg__TargetDetectionArray *)allocator.allocate(sizeof(loader_interfaces__msg__TargetDetectionArray), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(loader_interfaces__msg__TargetDetectionArray));
  bool success = loader_interfaces__msg__TargetDetectionArray__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
loader_interfaces__msg__TargetDetectionArray__destroy(loader_interfaces__msg__TargetDetectionArray * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    loader_interfaces__msg__TargetDetectionArray__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
loader_interfaces__msg__TargetDetectionArray__Sequence__init(loader_interfaces__msg__TargetDetectionArray__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  loader_interfaces__msg__TargetDetectionArray * data = NULL;

  if (size) {
    if (size > SIZE_MAX / sizeof(loader_interfaces__msg__TargetDetectionArray)) {
      return false;
    }
    data = (loader_interfaces__msg__TargetDetectionArray *)allocator.zero_allocate(size, sizeof(loader_interfaces__msg__TargetDetectionArray), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = loader_interfaces__msg__TargetDetectionArray__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        loader_interfaces__msg__TargetDetectionArray__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
loader_interfaces__msg__TargetDetectionArray__Sequence__fini(loader_interfaces__msg__TargetDetectionArray__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      loader_interfaces__msg__TargetDetectionArray__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

loader_interfaces__msg__TargetDetectionArray__Sequence *
loader_interfaces__msg__TargetDetectionArray__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  loader_interfaces__msg__TargetDetectionArray__Sequence * array = (loader_interfaces__msg__TargetDetectionArray__Sequence *)allocator.allocate(sizeof(loader_interfaces__msg__TargetDetectionArray__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = loader_interfaces__msg__TargetDetectionArray__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
loader_interfaces__msg__TargetDetectionArray__Sequence__destroy(loader_interfaces__msg__TargetDetectionArray__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    loader_interfaces__msg__TargetDetectionArray__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
loader_interfaces__msg__TargetDetectionArray__Sequence__are_equal(const loader_interfaces__msg__TargetDetectionArray__Sequence * lhs, const loader_interfaces__msg__TargetDetectionArray__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!loader_interfaces__msg__TargetDetectionArray__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
loader_interfaces__msg__TargetDetectionArray__Sequence__copy(
  const loader_interfaces__msg__TargetDetectionArray__Sequence * input,
  loader_interfaces__msg__TargetDetectionArray__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    if (input->size > SIZE_MAX / sizeof(loader_interfaces__msg__TargetDetectionArray)) {
      return false;
    }
    const size_t allocation_size =
      input->size * sizeof(loader_interfaces__msg__TargetDetectionArray);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    loader_interfaces__msg__TargetDetectionArray * data =
      (loader_interfaces__msg__TargetDetectionArray *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!loader_interfaces__msg__TargetDetectionArray__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          loader_interfaces__msg__TargetDetectionArray__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!loader_interfaces__msg__TargetDetectionArray__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
