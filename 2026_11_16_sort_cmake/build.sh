#!/bin/bash

set -e

cd "$(dirname "$0")"

cmake -S . -B build_ninja -G Ninja -DCMAKE_BUILD_TYPE=Release

cmake --build build_ninja --parallel 3
