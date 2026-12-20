#!/bin/sh
set -eu

example_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
repo_dir=$(CDPATH= cd -- "$example_dir/../.." && pwd)
. "$repo_dir/harness.sh"
harness_init

"${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror \
    "$example_dir/cpp/exchange.cpp" -o "$HARNESS_BUILD_DIR/exchange"
run_sample exchange 'C++: std::exchange and vector element addresses' \
    "$HARNESS_BUILD_DIR/exchange"

run_sample take-and-swap 'Rust: mem::take, mem::swap and mem::replace' \
    "${CARGO:-cargo}" run --quiet --locked \
        --manifest-path "$example_dir/rust/Cargo.toml"
