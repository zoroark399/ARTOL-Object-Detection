from setuptools import find_packages
from setuptools import setup

setup(
  name='loader_interfaces',
  version='1.0.0',
  packages=find_packages(
      include=('loader_interfaces', 'loader_interfaces.*')),
)
