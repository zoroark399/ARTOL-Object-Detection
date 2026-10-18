#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};


#[link(name = "loader_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__loader_interfaces__msg__TargetDetection() -> *const std::ffi::c_void;
}

#[link(name = "loader_interfaces__rosidl_generator_c")]
extern "C" {
    fn loader_interfaces__msg__TargetDetection__init(msg: *mut TargetDetection) -> bool;
    fn loader_interfaces__msg__TargetDetection__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<TargetDetection>, size: usize) -> bool;
    fn loader_interfaces__msg__TargetDetection__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<TargetDetection>);
    fn loader_interfaces__msg__TargetDetection__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<TargetDetection>, out_seq: *mut rosidl_runtime_rs::Sequence<TargetDetection>) -> bool;
}

// Corresponds to loader_interfaces__msg__TargetDetection
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// Identified object category (e.g., "ore_pile", "hazard", "hopper_intake")

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct TargetDetection {

    // This member is not documented.
    #[allow(missing_docs)]
    pub class_name: rosidl_runtime_rs::String,

    /// 2D pixel coordinates of the detection: [x_min, y_min, x_max, y_max]
    pub bounding_box: [i32; 4],

    /// Calculated average depth across the bounding box (in meters)
    pub distance: f32,

    /// Detection probability / confidence score
    pub confidence: f32,

}



impl Default for TargetDetection {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !loader_interfaces__msg__TargetDetection__init(&mut msg as *mut _) {
        panic!("Call to loader_interfaces__msg__TargetDetection__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for TargetDetection {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { loader_interfaces__msg__TargetDetection__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { loader_interfaces__msg__TargetDetection__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { loader_interfaces__msg__TargetDetection__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for TargetDetection {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for TargetDetection where Self: Sized {
  const TYPE_NAME: &'static str = "loader_interfaces/msg/TargetDetection";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__loader_interfaces__msg__TargetDetection() }
  }
}


#[link(name = "loader_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__loader_interfaces__msg__TargetDetectionArray() -> *const std::ffi::c_void;
}

#[link(name = "loader_interfaces__rosidl_generator_c")]
extern "C" {
    fn loader_interfaces__msg__TargetDetectionArray__init(msg: *mut TargetDetectionArray) -> bool;
    fn loader_interfaces__msg__TargetDetectionArray__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<TargetDetectionArray>, size: usize) -> bool;
    fn loader_interfaces__msg__TargetDetectionArray__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<TargetDetectionArray>);
    fn loader_interfaces__msg__TargetDetectionArray__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<TargetDetectionArray>, out_seq: *mut rosidl_runtime_rs::Sequence<TargetDetectionArray>) -> bool;
}

// Corresponds to loader_interfaces__msg__TargetDetectionArray
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct TargetDetectionArray {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,


    // This member is not documented.
    #[allow(missing_docs)]
    pub detections: rosidl_runtime_rs::Sequence<super::super::msg::rmw::TargetDetection>,

}



impl Default for TargetDetectionArray {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !loader_interfaces__msg__TargetDetectionArray__init(&mut msg as *mut _) {
        panic!("Call to loader_interfaces__msg__TargetDetectionArray__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for TargetDetectionArray {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { loader_interfaces__msg__TargetDetectionArray__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { loader_interfaces__msg__TargetDetectionArray__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { loader_interfaces__msg__TargetDetectionArray__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for TargetDetectionArray {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for TargetDetectionArray where Self: Sized {
  const TYPE_NAME: &'static str = "loader_interfaces/msg/TargetDetectionArray";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__loader_interfaces__msg__TargetDetectionArray() }
  }
}


