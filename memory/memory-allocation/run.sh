#!/bin/sh
set -eu

example_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
repo_dir=$(CDPATH= cd -- "$example_dir/../.." && pwd)
. "$repo_dir/harness.sh"
harness_init

"${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra -Werror \
    "$example_dir/cpp/allocation.cpp" -o "$HARNESS_BUILD_DIR/memory-allocation"

run_sample memory-allocation 'C++ allocation benchmark (-O3)' \
    "$HARNESS_BUILD_DIR/memory-allocation"
