#!/bin/sh
set -eu

example_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
repo_dir=$(CDPATH= cd -- "$example_dir/../.." && pwd)
. "$repo_dir/harness.sh"
harness_init

run_sample member-destruction-order-rust 'Rust: shared pool ownership' \
    "${CARGO:-cargo}" run --quiet --locked \
        --manifest-path "$example_dir/rust/Cargo.toml"

"${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror \
    "$example_dir/cpp/member_destruction_order.cpp" -o "$HARNESS_BUILD_DIR/member_destruction_order"
harness_heading 'C++: member destruction order'
printf '%s\n' 'Running in a separate process; the result is not predictable.'
status=0
sh -c '"$@"' sh "$HARNESS_BUILD_DIR/member_destruction_order" \
    >"$HARNESS_BUILD_DIR/bad.out" 2>&1 || status=$?
cat "$HARNESS_BUILD_DIR/bad.out"
printf 'Child exit status: %s (undefined behavior may produce any result)\n' "$status"
