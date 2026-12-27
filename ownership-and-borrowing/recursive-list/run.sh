#!/bin/sh
set -eu

example_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
repo_dir=$(CDPATH= cd -- "$example_dir/../.." && pwd)
. "$repo_dir/harness.sh"
harness_init

run_sample recursive-list-rust 'Rust: raw pointers and Box' \
    "${CARGO:-cargo}" run --quiet --locked --manifest-path "$example_dir/rust/Cargo.toml"

"${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror \
    "$example_dir/cpp/recursive_list.cpp" -o "$HARNESS_BUILD_DIR/recursive_list"
run_sample recursive-list-cpp 'C++: raw pointers and unique_ptr' \
    "$HARNESS_BUILD_DIR/recursive_list"
