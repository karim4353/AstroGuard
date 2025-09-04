# Docker build environment 
# Dockerfile for AstroGuard firmware development and testing

FROM ubuntu:22.04

# Install dependencies
RUN apt-get update && apt-get install -y \
    gcc-arm-none-eabi \
    cmake \
    make \
    python3 \
    python3-pip \
    python3-venv \
    clang-format \
    git \
    && rm -rf /var/lib/apt/lists/*

# Set up Python environment
WORKDIR /astroguard
COPY ml/requirements.txt .
RUN python3 -m venv venv && \
    . venv/bin/activate && \
    pip install --upgrade pip && \
    pip install -r requirements.txt

# Copy project files
COPY . .

# Set up build directory
RUN mkdir build

# Default command: build and test
CMD ["/bin/bash", "-c", "cd build && cmake .. && make && ../scripts/test.sh"]