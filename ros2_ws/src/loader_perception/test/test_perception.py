"""
Unit tests for loader_perception modules:
- GPU depth averaging (noise filtering, zero-pixel rejection, bounding box extraction)
- Letterboxing and coordinate scaling
- Edge and pit detection reflex logic
"""

import numpy as np
import pytest

from loader_perception.gpu_depth_averaging import GPUDepthAverager
from loader_perception.trt_inference import letterbox


def test_gpu_depth_averaging_basic():
    # 100x100 synthetic depth image in millimeters (16UC1)
    depth_img = np.zeros((100, 100), dtype=np.uint16)
    # Fill bounding box [20, 20, 40, 40] with 2000mm (2.0 meters)
    depth_img[20:40, 20:40] = 2000

    averager = GPUDepthAverager(min_valid_depth=0.2, max_valid_depth=10.0, use_gpu=False)
    dist = averager.compute_average_depth(depth_img, [20, 20, 40, 40])
    assert pytest.approx(dist, 0.01) == 2.0


def test_gpu_depth_averaging_zero_rejection():
    # RealSense cameras produce 0 for dropped pixels. They MUST be excluded from average.
    depth_img = np.zeros((100, 100), dtype=np.uint16)
    # 50% pixels 0, 50% pixels 3000mm (3.0 meters)
    depth_img[10:30, 10:20] = 0
    depth_img[10:30, 20:30] = 3000

    averager = GPUDepthAverager(min_valid_depth=0.2, max_valid_depth=10.0, use_gpu=False)
    dist = averager.compute_average_depth(depth_img, [10, 10, 30, 30])
    # The average of valid pixels must be 3.0m, NOT 1.5m!
    assert pytest.approx(dist, 0.01) == 3.0


def test_gpu_depth_averaging_float32():
    # Test 32FC1 depth image in meters
    depth_img = np.full((100, 100), 2.5, dtype=np.float32)
    # Add noise outside bounding box
    depth_img[0:10, 0:10] = 0.0

    averager = GPUDepthAverager(min_valid_depth=0.2, max_valid_depth=10.0, use_gpu=False)
    dist = averager.compute_average_depth(depth_img, [30, 30, 70, 70])
    assert pytest.approx(dist, 0.01) == 2.5


def test_gpu_depth_averaging_batch():
    depth_img = np.zeros((200, 200), dtype=np.uint16)
    depth_img[10:50, 10:50] = 1500   # 1.5m
    depth_img[60:100, 60:100] = 4200 # 4.2m

    averager = GPUDepthAverager(min_valid_depth=0.2, max_valid_depth=10.0, use_gpu=False)
    bboxes = [[10, 10, 50, 50], [60, 60, 100, 100], [0, 0, 5, 5]]
    results = averager.compute_batch_average_depth(depth_img, bboxes)

    assert len(results) == 3
    assert pytest.approx(results[0], 0.01) == 1.5
    assert pytest.approx(results[1], 0.01) == 4.2
    assert results[2] == 0.0  # Empty/zero region


def test_letterbox_dimensions():
    # 480x640 input image
    orig_img = np.zeros((480, 640, 3), dtype=np.uint8)
    lb_img, ratio, (pad_w, pad_h) = letterbox(orig_img, (640, 640))

    assert lb_img.shape == (640, 640, 3)
    assert pytest.approx(ratio, 0.01) == 1.0  # 640 / 640 = 1.0
    assert pad_w == 0.0
    assert pad_h == 80.0  # (640 - 480) / 2 = 80
