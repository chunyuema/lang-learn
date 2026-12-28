#!/bin/sh
set -eu

example_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
repo_dir=$(CDPATH= cd -- "$example_dir/../.." && pwd)
. "$repo_dir/harness.sh"
harness_init

"${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror \
    "$example_dir/cpp/sizeof_alignof.cpp" -o "$HARNESS_BUILD_DIR/sizeof-alignof"

run_sample sizeof-alignof 'C++: sizeof and alignof' \
    "$HARNESS_BUILD_DIR/sizeof-alignof"

"${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror \
    "$example_dir/cpp/tail_padding.cpp" -o "$HARNESS_BUILD_DIR/tail-padding"

run_sample tail-padding 'C++: tail padding in an array' \
    "$HARNESS_BUILD_DIR/tail-padding"

run_sample rust-alignment 'Rust: memory alignment' \
    "${CARGO:-cargo}" run --quiet --locked \
        --manifest-path "$example_dir/rust/Cargo.toml" --target-dir "$HARNESS_BUILD_DIR"
