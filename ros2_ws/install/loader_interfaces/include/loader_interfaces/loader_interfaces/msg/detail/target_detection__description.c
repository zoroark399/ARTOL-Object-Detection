// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from loader_interfaces:msg/TargetDetection.idl
// generated code does not contain a copyright notice

#include "loader_interfaces/msg/detail/target_detection__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_loader_interfaces
const rosidl_type_hash_t *
loader_interfaces__msg__TargetDetection__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x94, 0x10, 0x21, 0xdc, 0xad, 0x5b, 0x72, 0xc4,
      0xbe, 0xdd, 0xb6, 0x50, 0xe3, 0xf5, 0x40, 0x26,
      0x00, 0xf0, 0x1d, 0x7c, 0x33, 0x35, 0x90, 0x52,
      0x09, 0x65, 0xea, 0xb4, 0x54, 0x09, 0xb5, 0x95,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char loader_interfaces__msg__TargetDetection__TYPE_NAME[] = "loader_interfaces/msg/TargetDetection";

// Define type names, field names, and default values
static char loader_interfaces__msg__TargetDetection__FIELD_NAME__class_name[] = "class_name";
static char loader_interfaces__msg__TargetDetection__FIELD_NAME__bounding_box[] = "bounding_box";
static char loader_interfaces__msg__TargetDetection__FIELD_NAME__distance[] = "distance";
static char loader_interfaces__msg__TargetDetection__FIELD_NAME__confidence[] = "confidence";

static rosidl_runtime_c__type_description__Field loader_interfaces__msg__TargetDetection__FIELDS[] = {
  {
    {loader_interfaces__msg__TargetDetection__FIELD_NAME__class_name, 10, 10},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_STRING,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {loader_interfaces__msg__TargetDetection__FIELD_NAME__bounding_box, 12, 12},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT32_ARRAY,
      4,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {loader_interfaces__msg__TargetDetection__FIELD_NAME__distance, 8, 8},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {loader_interfaces__msg__TargetDetection__FIELD_NAME__confidence, 10, 10},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
loader_interfaces__msg__TargetDetection__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {loader_interfaces__msg__TargetDetection__TYPE_NAME, 37, 37},
      {loader_interfaces__msg__TargetDetection__FIELDS, 4, 4},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "# Identified object category (e.g., \"ore_pile\", \"hazard\", \"hopper_intake\")\n"
  "string class_name\n"
  "\n"
  "# 2D pixel coordinates of the detection: [x_min, y_min, x_max, y_max]\n"
  "int32[4] bounding_box\n"
  "\n"
  "# Calculated average depth across the bounding box (in meters)\n"
  "float32 distance\n"
  "\n"
  "# Detection probability / confidence score [0.0 - 1.0]\n"
  "float32 confidence";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
loader_interfaces__msg__TargetDetection__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {loader_interfaces__msg__TargetDetection__TYPE_NAME, 37, 37},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 342, 342},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
loader_interfaces__msg__TargetDetection__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *loader_interfaces__msg__TargetDetection__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
