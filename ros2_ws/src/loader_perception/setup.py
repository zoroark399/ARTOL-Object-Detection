import os
from glob import glob
from setuptools import setup, find_packages

package_name = 'loader_perception'

setup(
    name=package_name,
    version='1.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages', ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        (os.path.join('share', package_name, 'launch'), glob('launch/*.launch.py')),
        (os.path.join('share', package_name, 'config'), glob('config/*.yaml')),
        (os.path.join('share', package_name, 'scripts'), glob('scripts/*.py')),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='Ongareesh Sivasankar',
    maintainer_email='ongasp@mun.ca',
    description='ROS 2 Foxy perception and reflex safety package for autonomous bulk storage loader',
    license='Apache-2.0',
    entry_points={
        'console_scripts': [
            'loader_vision_node = loader_perception.loader_vision_node:main',
            'edge_detector_node = loader_perception.edge_detector_node:main',
            'mock_camera_publisher = loader_perception.mock_camera_publisher:main',
        ],
    },
)
