# generated from rosidl_cmake/cmake/rosidl_cmake_aggregate_target-extras.cmake.in

# Create a convenience aggregate target loader_interfaces::loader_interfaces
# that links all generated interface targets, so downstream packages can use
# a single modern CMake target name instead of ${loader_interfaces_TARGETS}.
if(loader_interfaces_TARGETS AND NOT TARGET loader_interfaces::loader_interfaces)
  add_library(loader_interfaces::loader_interfaces INTERFACE IMPORTED)
  set_target_properties(loader_interfaces::loader_interfaces PROPERTIES
    INTERFACE_LINK_LIBRARIES "${loader_interfaces_TARGETS}")
endif()
