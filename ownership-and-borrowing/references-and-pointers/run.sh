#!/bin/sh
set -eu

example_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
repo_dir=$(CDPATH= cd -- "$example_dir/../.." && pwd)
. "$repo_dir/harness.sh"
harness_init

harness_heading() {
    printf '%s\n' "------- $1 -------"
}

for sample in references_and_pointers recursive_list; do
    case "$sample" in
        references_and_pointers) title='References and Pointers' ;;
        recursive_list) title='Recursive List' ;;
    esac
    printf '%s\n' "====== $title ======"
    run_sample "rust-$sample" "Rust" \
        "${CARGO:-cargo}" run --quiet --locked \
        --manifest-path "$example_dir/rust/Cargo.toml" --bin "$sample"
    "${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror \
        "$example_dir/cpp/$sample.cpp" -o "$HARNESS_BUILD_DIR/$sample"
    run_sample "cpp-$sample" "C++" "$HARNESS_BUILD_DIR/$sample"
done
