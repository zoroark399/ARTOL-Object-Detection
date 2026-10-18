# generated from rosidl_generator_py/resource/_idl.py.em
# with input from loader_interfaces:msg/TargetDetection.idl
# generated code does not contain a copyright notice

from __future__ import annotations

import collections.abc
import os
import typing

import rosidl_pycommon.interface_base_classes

if typing.TYPE_CHECKING:
    from ctypes import Structure

    class PyCapsule(Structure):
        pass  # don't need to define the full structure


# This is being done at the module level and not on the instance level to avoid looking
# for the same variable multiple times on each instance. This variable is not supposed to
# change during runtime so it makes sense to only look for it once.
ros_python_check_fields = os.getenv('ROS_PYTHON_CHECK_FIELDS', default='')


if typing.TYPE_CHECKING:
    import numpy.typing  # noqa: E402, I100, I201, I300


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

# Member 'bounding_box'
import numpy  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_TargetDetection(rosidl_pycommon.interface_base_classes.MessageTypeSupportMeta):
    """Metaclass of message 'TargetDetection'."""

    _CREATE_ROS_MESSAGE: typing.ClassVar[typing.Optional[PyCapsule]] = None
    _CONVERT_FROM_PY: typing.ClassVar[typing.Optional[PyCapsule]] = None
    _CONVERT_TO_PY: typing.ClassVar[typing.Optional[PyCapsule]] = None
    _DESTROY_ROS_MESSAGE: typing.ClassVar[typing.Optional[PyCapsule]] = None
    _TYPE_SUPPORT: typing.ClassVar[typing.Optional[PyCapsule]] = None

    class TargetDetectionConstants(typing.TypedDict):
        pass

    __constants: TargetDetectionConstants = {
    }

    @classmethod
    def __import_type_support__(cls) -> None:
        try:
            from rosidl_generator_py import import_type_support  # type: ignore[attr-defined]
            module = import_type_support('loader_interfaces')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'loader_interfaces.msg.TargetDetection')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__target_detection
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__target_detection
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__target_detection
            cls._TYPE_SUPPORT = module.type_support_msg__msg__target_detection
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__target_detection

    @classmethod
    def __prepare__(metacls, name: str, bases: tuple[type[typing.Any], ...], /, **kwds: typing.Any) -> collections.abc.MutableMapping[str, object]:
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class TargetDetection(rosidl_pycommon.interface_base_classes.BaseMessage, metaclass=Metaclass_TargetDetection):
    """Message class 'TargetDetection'."""

    __slots__ = [
        '_class_name',
        '_bounding_box',
        '_distance',
        '_confidence',
        '_check_fields',
    ]

    _fields_and_field_types: dict[str, str] = {
        'class_name': 'string',
        'bounding_box': 'int32[4]',
        'distance': 'float',
        'confidence': 'float',
    }

    # This attribute is used to store an rosidl_parser.definition variable
    # related to the data type of each of the components the message.
    SLOT_TYPES: tuple[rosidl_parser.definition.AbstractType, ...] = (
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('int32'), 4),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
    )

    def __init__(self, *,
                 class_name: typing.Optional[str] = None,  # noqa: E501
                 bounding_box: typing.Optional[typing.Union[numpy.typing.NDArray[numpy.int32], collections.abc.Sequence[int]]] = None,  # noqa: E501
                 distance: typing.Optional[float] = None,  # noqa: E501
                 confidence: typing.Optional[float] = None,  # noqa: E501
                 check_fields: typing.Optional[bool] = None) -> None:
        if check_fields is not None:
            self._check_fields = check_fields
        else:
            self._check_fields = ros_python_check_fields == '1'
        self.class_name = class_name if class_name is not None else str()
        if bounding_box is None:
            self.bounding_box = numpy.zeros(4, dtype=numpy.int32)
        else:
            self.bounding_box = bounding_box
        self.distance = distance if distance is not None else float()
        self.confidence = confidence if confidence is not None else float()

    def __repr__(self) -> str:
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args: list[str] = []
        for s, t in zip(self.get_fields_and_field_types().keys(), self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    from rosidl_buffer import Buffer as _RosidlBuffer
                    if not isinstance(field, _RosidlBuffer):
                        if self._check_fields:
                            assert fieldstr.startswith('array(')
                        prefix = "array('X', "
                        suffix = ')'
                        fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other: object) -> bool:
        if not isinstance(other, TargetDetection):
            return False
        if self.class_name != other.class_name:
            return False
        if any(self.bounding_box != other.bounding_box):
            return False
        if self.distance != other.distance:
            return False
        if self.confidence != other.confidence:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls) -> dict[str, str]:
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def class_name(self) -> str:
        """Message field 'class_name'."""
        return self._class_name

    @class_name.setter
    def class_name(self, value: str) -> None:

        if self._check_fields:
            if False:  # Done for templating alignment
                pass
            else:
                assert \
                    isinstance(value, str), \
                    "The 'class_name' field must be of type 'str'"

        self._class_name = value

    @builtins.property
    def bounding_box(self) -> typing.Annotated[typing.Any, numpy.typing.NDArray[numpy.int32]]:   # typing.Annotated can be remove after mypy 1.16+ see mypy#3004
        """Message field 'bounding_box'."""
        return self._bounding_box

    @bounding_box.setter
    def bounding_box(self, value: typing.Union[numpy.typing.NDArray[numpy.int32], collections.abc.Sequence[int]]) -> None:
        if isinstance(value, collections.abc.Set):
            import warnings
            warnings.warn(
                'Using set or subclass of set is deprecated,'
                ' please use a subclass of collections.abc.Sequence like list',
                DeprecationWarning)

        if self._check_fields:
            if isinstance(value, numpy.ndarray):
                assert value.dtype == numpy.int32, \
                    "The 'bounding_box' numpy.ndarray() must have the dtype of 'numpy.int32'"
                assert value.size == 4, \
                    "The 'bounding_box' numpy.ndarray() must have a size of 4"
            else:
                assert \
                    ((isinstance(value, collections.abc.Sequence) or
                     isinstance(value, collections.abc.Set)) and
                     not isinstance(value, str) and
                     not isinstance(value, collections.UserString) and
                     len(value) == 4 and
                     all(isinstance(v, int) for v in value) and
                     all(val >= -2147483648 and val < 2147483648 for val in value)), \
                    "The 'bounding_box' field must be sequence with length 4 and each value of type 'int' and each integer in [-2147483648, 2147483647]"

        if isinstance(value, numpy.ndarray):
            self._bounding_box = value
            return
        self._bounding_box = numpy.array(value, dtype=numpy.int32)

    @builtins.property
    def distance(self) -> float:
        """Message field 'distance'."""
        return self._distance

    @distance.setter
    def distance(self, value: float) -> None:

        if self._check_fields:
            if False:  # Done for templating alignment
                pass
            else:
                assert \
                    isinstance(value, float), \
                    "The 'distance' field must be of type 'float'"
                assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                    "The 'distance' field must be a float in [-3.402823466e+38, 3.402823466e+38]"

        self._distance = value

    @builtins.property
    def confidence(self) -> float:
        """Message field 'confidence'."""
        return self._confidence

    @confidence.setter
    def confidence(self, value: float) -> None:

        if self._check_fields:
            if False:  # Done for templating alignment
                pass
            else:
                assert \
                    isinstance(value, float), \
                    "The 'confidence' field must be of type 'float'"
                assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                    "The 'confidence' field must be a float in [-3.402823466e+38, 3.402823466e+38]"

        self._confidence = value
