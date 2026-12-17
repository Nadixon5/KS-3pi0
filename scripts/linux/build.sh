#!/bin/bash

PROJECT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd)"
BUILD_DIR="$PROJECT_DIR/build"
CMAKE_DIR="$PROJECT_DIR"

cmake -S "$CMAKE_DIR" -B "$BUILD_DIR"
cmake --build "$BUILD_DIR" --clean-first -j4