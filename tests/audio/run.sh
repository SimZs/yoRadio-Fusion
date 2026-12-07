#!/bin/sh
set -eu
radio_test_dir=$(mktemp -d)
trap 'rm -rf "$radio_test_dir"' EXIT HUP INT TERM
radio_source_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
for radio_test in test_pcm_saturate test_limiter; do
  "${CXX:-c++}" -std=c++20 -Ofast -fsanitize=undefined,float-cast-overflow "$radio_source_dir/$radio_test.cpp" -o "$radio_test_dir/$radio_test"
  "$radio_test_dir/$radio_test"
done
