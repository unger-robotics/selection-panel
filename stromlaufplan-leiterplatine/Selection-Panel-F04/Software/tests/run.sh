#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
build_test() {
    c++ -std=c++17 -DPANEL_MODULES="$1" -Itests -Ifirmware/include -Ifirmware/src tests/test.cpp firmware/src/{app,drivers,logic,hal}/*.cpp firmware/src/main.cpp -o "$work/test$1"
    "$work/test$1"
}
for modules in 1 2 3 4 5 6 7 8 9 10; do build_test "$modules"; done
