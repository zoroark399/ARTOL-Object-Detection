#!/usr/bin/env python3
"""
YOLOv8n TensorRT FP16 Export Utility for NVIDIA Jetson Xavier NX.

Converts trained PyTorch weights (best.pt) to high-performance TensorRT (.engine)
or ONNX format with FP16 precision.

Usage:
  python3 export_tensorrt.py --weights /path/to/best.pt --imgsz 640 --device 0 --format engine
"""

import argparse
import sys
import os


def export_model(weights_path: str, imgsz: int = 640, device: str = '0', half: bool = True, fmt: str = 'engine'):
    print(f"=======================================================")
    print(f"Exporting YOLOv8 model for Jetson Xavier NX")
    print(f"Weights : {weights_path}")
    print(f"Format  : {fmt}")
    print(f"Image Sz: {imgsz}")
    print(f"FP16    : {half}")
    print(f"Device  : {device}")
    print(f"=======================================================")

    try:
        from ultralytics import YOLO
    except ImportError:
        print("ERROR: 'ultralytics' is not installed in the current environment.")
        print("Install it via: pip3 install ultralytics")
        sys.exit(1)

    if not os.path.isfile(weights_path):
        print(f"ERROR: Model weights not found at: {weights_path}")
        sys.exit(1)

    model = YOLO(weights_path)

    export_kwargs = {
        'format': fmt,
        'imgsz': imgsz,
        'half': half,
        'device': device,
        'workspace': 4,  # Max TensorRT workspace size in GB
    }

    print(f"Starting export to {fmt}...")
    output_path = model.export(**export_kwargs)
    print(f"Export complete! Serialized model saved to: {output_path}")
    return output_path


def main():
    parser = argparse.ArgumentParser(description="Export YOLOv8n to TensorRT engine for Jetson")
    parser.add_argument('--weights', type=str, default='yolov8n.pt', help='Path to .pt weights')
    parser.add_argument('--imgsz', type=int, default=640, help='Inference image size (e.g. 640)')
    parser.add_argument('--device', type=str, default='0', help='CUDA device ID (e.g. 0)')
    parser.add_argument('--no-half', action='store_true', help='Disable FP16 half precision')
    parser.add_argument('--format', type=str, default='engine', choices=['engine', 'onnx'], help='Export format')

    args = parser.parse_args()
    export_model(
        weights_path=args.weights,
        imgsz=args.imgsz,
        device=args.device,
        half=not args.no_half,
        fmt=args.format
    )


if __name__ == '__main__':
    main()
