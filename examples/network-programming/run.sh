#!/bin/sh
set -eu

example_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
repo_dir=$(CDPATH= cd -- "$example_dir/../.." && pwd)
. "$repo_dir/harness.sh"
harness_init

if test "$#" -gt 0; then
    "${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror \
        "$example_dir/cpp/get_iface_ip.cpp" -o "$HARNESS_BUILD_DIR/get_iface_ip"

    run_sample get_iface_ip 'C++: looking up the first IPv4 address for an interface' \
        "$HARNESS_BUILD_DIR/get_iface_ip" "$@"
else
    "${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror \
        "$example_dir/cpp/getifaddrs.cpp" -o "$HARNESS_BUILD_DIR/getifaddrs"

    run_sample getifaddrs 'C++: walking the getifaddrs linked list' \
        "$HARNESS_BUILD_DIR/getifaddrs"
fi
