"""
GPU-Accelerated Depth Averaging Module for Autonomous Bulk Storage Loader.

Calculates the average metric depth across all valid pixels within detected
bounding boxes. Offloads computation to GPU (via CuPy or CUDA) on NVIDIA
Jetson Xavier NX, with automatic vectorized fallback for non-CUDA platforms.
"""

import logging
from typing import List, Tuple, Optional, Union
import numpy as np

logger = logging.getLogger(__name__)

# Check for CuPy (GPU accelerated array library on Jetson)
_CUPY_AVAILABLE = False
try:
    import cupy as cp
    _CUPY_AVAILABLE = True
except ImportError:
    cp = None


class GPUDepthAverager:
    """
    Computes average depth over 2D bounding boxes with GPU acceleration.
    """

    def __init__(self,
                 min_valid_depth: float = 0.15,
                 max_valid_depth: float = 12.0,
                 use_gpu: bool = True):
        """
        :param min_valid_depth: Minimum plausible distance in meters (rejects near-field noise/0).
        :param max_valid_depth: Maximum plausible distance in meters (rejects far noise/infinity).
        :param use_gpu: Whether to attempt GPU acceleration if CuPy/CUDA is available.
        """
        self.min_valid_depth = float(min_valid_depth)
        self.max_valid_depth = float(max_valid_depth)
        self.use_gpu = use_gpu and _CUPY_AVAILABLE

        if self.use_gpu:
            logger.info("GPUDepthAverager: CuPy CUDA acceleration ENABLED for depth averaging.")
        else:
            if not _CUPY_AVAILABLE and use_gpu:
                logger.info("GPUDepthAverager: CuPy not found. Using optimized NumPy vectorized fallback.")
            else:
                logger.info("GPUDepthAverager: Operating in CPU vectorized mode.")

    def compute_average_depth(self,
                              depth_img: np.ndarray,
                              bbox: Union[List[int], Tuple[int, int, int, int]]) -> float:
        """
        Computes the average metric depth (in meters) for all valid pixels in a bounding box.

        :param depth_img: RealSense depth image as 2D numpy array (16UC1 in mm or 32FC1 in m).
        :param bbox: [x_min, y_min, x_max, y_max] in pixel coordinates.
        :return: Average depth in meters, or 0.0 if no valid depth pixels exist.
        """
        results = self.compute_batch_average_depth(depth_img, [bbox])
        return results[0] if results else 0.0

    def compute_batch_average_depth(self,
                                    depth_img: np.ndarray,
                                    bboxes: List[Union[List[int], Tuple[int, int, int, int]]]) -> List[float]:
        """
        Computes the average metric depth for multiple bounding boxes in a single frame.

        :param depth_img: 2D numpy array (H, W).
        :param bboxes: List of [x_min, y_min, x_max, y_max].
        :return: List of average depths in meters.
        """
        if depth_img is None or len(bboxes) == 0:
            return []

        h, w = depth_img.shape[:2]
        is_uint16 = (depth_img.dtype == np.uint16)
        scale_factor = 0.001 if is_uint16 else 1.0

        if self.use_gpu:
            return self._compute_gpu(depth_img, bboxes, h, w, scale_factor)
        else:
            return self._compute_cpu(depth_img, bboxes, h, w, scale_factor)

    def _compute_gpu(self,
                     depth_img: np.ndarray,
                     bboxes: List[Union[List[int], Tuple[int, int, int, int]]],
                     h: int,
                     w: int,
                     scale_factor: float) -> List[float]:
        """
        GPU execution path using CuPy.
        """
        try:
            # Transfer depth matrix once to Jetson unified/GPU memory
            d_gpu = cp.asarray(depth_img)
            min_thresh = self.min_valid_depth / scale_factor
            max_thresh = self.max_valid_depth / scale_factor

            depths = []
            for bbox in bboxes:
                x_min = max(0, min(int(bbox[0]), w - 1))
                y_min = max(0, min(int(bbox[1]), h - 1))
                x_max = max(0, min(int(bbox[2]), w))
                y_max = max(0, min(int(bbox[3]), h))

                if x_max <= x_min or y_max <= y_min:
                    depths.append(0.0)
                    continue

                roi_gpu = d_gpu[y_min:y_max, x_min:x_max]
                # Filter out dropped pixels (0) and out-of-range readings
                valid_mask = (roi_gpu > min_thresh) & (roi_gpu < max_thresh)
                valid_pixels = roi_gpu[valid_mask]

                if valid_pixels.size > 0:
                    avg_val = float(cp.mean(valid_pixels).get()) * scale_factor
                    depths.append(round(avg_val, 3))
                else:
                    depths.append(0.0)

            return depths
        except Exception as e:
            logger.warning("GPU depth averaging failed (%s); falling back to CPU.", str(e))
            return self._compute_cpu(depth_img, bboxes, h, w, scale_factor)

    def _compute_cpu(self,
                     depth_img: np.ndarray,
                     bboxes: List[Union[List[int], Tuple[int, int, int, int]]],
                     h: int,
                     w: int,
                     scale_factor: float) -> List[float]:
        """
        CPU execution path using vectorized NumPy slicing and boolean indexing.
        """
        min_thresh = self.min_valid_depth / scale_factor
        max_thresh = self.max_valid_depth / scale_factor

        depths = []
        for bbox in bboxes:
            x_min = max(0, min(int(bbox[0]), w - 1))
            y_min = max(0, min(int(bbox[1]), h - 1))
            x_max = max(0, min(int(bbox[2]), w))
            y_max = max(0, min(int(bbox[3]), h))

            if x_max <= x_min or y_max <= y_min:
                depths.append(0.0)
                continue

            roi = depth_img[y_min:y_max, x_min:x_max]
            valid_mask = (roi > min_thresh) & (roi < max_thresh)
            if roi.dtype == np.float32:
                valid_mask = valid_mask & np.isfinite(roi)

            valid_pixels = roi[valid_mask]

            if valid_pixels.size > 0:
                avg_val = float(np.mean(valid_pixels)) * scale_factor
                depths.append(round(avg_val, 3))
            else:
                depths.append(0.0)

        return depths
