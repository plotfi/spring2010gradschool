#!/bin/bash

export PATH="/usr/local/cuda/bin:$PATH"
export LD_LIBRARY_PATH="/usr/local/cuda/lib:/usr/local/cuda/lib64"
export CUDA_INSTALL_PATH="/usr/local/cuda"
export INCLUDES="-I/usr/local/cuda/include -I~/NVIDIA_GPU_Computing_SDK/C/common/inc"

