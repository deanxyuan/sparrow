#!/bin/bash

# Default values
cleanup=0
dir_name="build"
num_of_jobs=$(nproc 2>/dev/null || echo 2)
build_static=0
build_tests=0
build_type="RelWithDebInfo"

usage() {
    echo "usage: build.sh [options]"
    echo
    echo "Build sparrow library."
    echo
    echo "options:"
    echo "  -c              clean before building"
    echo "  -d <dir>        build directory (default: build)"
    echo "  -j <n>          number of parallel jobs (default: nproc)"
    echo "  -s              build static library"
    echo "  -t <type>       build type: Debug / Release / RelWithDebInfo (default: RelWithDebInfo)"
    echo "  --tests         build unit tests"
    echo "  -h              show this help"
    echo
    echo "examples:"
    echo "  ./build.sh"
    echo "  ./build.sh -c -j 4 -t Release"
    echo "  ./build.sh -s --tests"
    exit 0
}

# Parse command line arguments
while [ $# -gt 0 ]; do
    case "$1" in
        -h) usage ;;
        -c) cleanup=1 ;;
        -d) dir_name="$2"; shift ;;
        -j) num_of_jobs="$2"; shift ;;
        -s) build_static=1 ;;
        -t) build_type="$2"; shift ;;
        --tests) build_tests=1 ;;
        *) echo "unknown option: $1"; exit 1 ;;
    esac
    shift
done

# Get project directories
project_source_dir=$(cd "$(dirname "$0")" && pwd)
current_build_path="$project_source_dir/$dir_name"

echo "project_source_dir: $project_source_dir"
echo "build_type: $build_type"
echo "parallel jobs: $num_of_jobs"

# Clean
if [ $cleanup -eq 1 ] && [ -d "$current_build_path" ]; then
    echo "Cleaning build directory..."
    rm -rf "$current_build_path"
fi

# Create build directory
mkdir -p "$current_build_path"

# Configure
cd "$current_build_path" || exit 1

cmake_args="$project_source_dir -DCMAKE_BUILD_TYPE=$build_type"

if [ $build_static -eq 1 ]; then
    cmake_args="$cmake_args -DBUILD_SHARED_LIBRARY=OFF"
fi
if [ $build_tests -eq 1 ]; then
    cmake_args="$cmake_args -DBUILD_TESTS=ON"
fi

echo "cmake $cmake_args"
cmake $cmake_args || {
    echo "CMake configuration failed"
    exit 1
}

# Build
echo "cmake --build . --config $build_type --parallel $num_of_jobs"
cmake --build . --config "$build_type" --parallel "$num_of_jobs" || {
    echo "Build failed"
    exit 1
}

echo "Build succeeded."
