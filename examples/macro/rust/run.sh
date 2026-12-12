#!/bin/sh
set -eu

example_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
repo_dir=$(CDPATH= cd -- "$example_dir/../../.." && pwd)
. "$repo_dir/harness.sh"

# Keep the prompt visible while the program waits for input.
harness_heading 'Rust macro practice'
exec "${CARGO:-cargo}" run --quiet --locked --manifest-path "$example_dir/Cargo.toml" -- "$@"
