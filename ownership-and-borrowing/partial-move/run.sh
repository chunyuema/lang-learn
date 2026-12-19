#!/bin/sh
set -eu

example_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
repo_dir=$(CDPATH= cd -- "$example_dir/../.." && pwd)
. "$repo_dir/harness.sh"
harness_init

run_sample partial-move 'Rust: partial moves' \
    "${CARGO:-cargo}" run --quiet --locked \
        --manifest-path "$example_dir/Cargo.toml"
