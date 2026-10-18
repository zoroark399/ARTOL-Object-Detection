// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from loader_interfaces:msg/TargetDetection.idl
// generated code does not contain a copyright notice
#include "loader_interfaces/msg/detail/target_detection__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `class_name`
#include "rosidl_runtime_c/string_functions.h"

bool
loader_interfaces__msg__TargetDetection__init(loader_interfaces__msg__TargetDetection * msg)
{
  if (!msg) {
    return false;
  }
  // class_name
  if (!rosidl_runtime_c__String__init(&msg->class_name)) {
    loader_interfaces__msg__TargetDetection__fini(msg);
    return false;
  }
  // bounding_box
  // distance
  // confidence
  return true;
}

void
loader_interfaces__msg__TargetDetection__fini(loader_interfaces__msg__TargetDetection * msg)
{
  if (!msg) {
    return;
  }
  // class_name
  rosidl_runtime_c__String__fini(&msg->class_name);
  // bounding_box
  // distance
  // confidence
}

bool
loader_interfaces__msg__TargetDetection__are_equal(const loader_interfaces__msg__TargetDetection * lhs, const loader_interfaces__msg__TargetDetection * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // class_name
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->class_name), &(rhs->class_name)))
  {
    return false;
  }
  // bounding_box
  for (size_t i = 0; i < 4; ++i) {
    if (lhs->bounding_box[i] != rhs->bounding_box[i]) {
      return false;
    }
  }
  // distance
  if (lhs->distance != rhs->distance) {
    return false;
  }
  // confidence
  if (lhs->confidence != rhs->confidence) {
    return false;
  }
  return true;
}

bool
loader_interfaces__msg__TargetDetection__copy(
  const loader_interfaces__msg__TargetDetection * input,
  loader_interfaces__msg__TargetDetection * output)
{
  if (!input || !output) {
    return false;
  }
  // class_name
  if (!rosidl_runtime_c__String__copy(
      &(input->class_name), &(output->class_name)))
  {
    return false;
  }
  // bounding_box
  for (size_t i = 0; i < 4; ++i) {
    output->bounding_box[i] = input->bounding_box[i];
  }
  // distance
  output->distance = input->distance;
  // confidence
  output->confidence = input->confidence;
  return true;
}

loader_interfaces__msg__TargetDetection *
loader_interfaces__msg__TargetDetection__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  loader_interfaces__msg__TargetDetection * msg = (loader_interfaces__msg__TargetDetection *)allocator.allocate(sizeof(loader_interfaces__msg__TargetDetection), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(loader_interfaces__msg__TargetDetection));
  bool success = loader_interfaces__msg__TargetDetection__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
loader_interfaces__msg__TargetDetection__destroy(loader_interfaces__msg__TargetDetection * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    loader_interfaces__msg__TargetDetection__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
loader_interfaces__msg__TargetDetection__Sequence__init(loader_interfaces__msg__TargetDetection__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  loader_interfaces__msg__TargetDetection * data = NULL;

  if (size) {
    if (size > SIZE_MAX / sizeof(loader_interfaces__msg__TargetDetection)) {
      return false;
    }
    data = (loader_interfaces__msg__TargetDetection *)allocator.zero_allocate(size, sizeof(loader_interfaces__msg__TargetDetection), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = loader_interfaces__msg__TargetDetection__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        loader_interfaces__msg__TargetDetection__fini(&data[i - 1]);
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
loader_interfaces__msg__TargetDetection__Sequence__fini(loader_interfaces__msg__TargetDetection__Sequence * array)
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
      loader_interfaces__msg__TargetDetection__fini(&array->data[i]);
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

loader_interfaces__msg__TargetDetection__Sequence *
loader_interfaces__msg__TargetDetection__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  loader_interfaces__msg__TargetDetection__Sequence * array = (loader_interfaces__msg__TargetDetection__Sequence *)allocator.allocate(sizeof(loader_interfaces__msg__TargetDetection__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = loader_interfaces__msg__TargetDetection__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
loader_interfaces__msg__TargetDetection__Sequence__destroy(loader_interfaces__msg__TargetDetection__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    loader_interfaces__msg__TargetDetection__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
loader_interfaces__msg__TargetDetection__Sequence__are_equal(const loader_interfaces__msg__TargetDetection__Sequence * lhs, const loader_interfaces__msg__TargetDetection__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!loader_interfaces__msg__TargetDetection__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
loader_interfaces__msg__TargetDetection__Sequence__copy(
  const loader_interfaces__msg__TargetDetection__Sequence * input,
  loader_interfaces__msg__TargetDetection__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    if (input->size > SIZE_MAX / sizeof(loader_interfaces__msg__TargetDetection)) {
      return false;
    }
    const size_t allocation_size =
      input->size * sizeof(loader_interfaces__msg__TargetDetection);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    loader_interfaces__msg__TargetDetection * data =
      (loader_interfaces__msg__TargetDetection *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!loader_interfaces__msg__TargetDetection__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          loader_interfaces__msg__TargetDetection__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!loader_interfaces__msg__TargetDetection__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
