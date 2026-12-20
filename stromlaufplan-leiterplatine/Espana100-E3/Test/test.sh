#!/bin/sh
set -eu
cd "$(dirname "$0")"
exe=$(mktemp)
trap 'rm -f "$exe"' EXIT
for core in 2 3; do
 c++ -std=c++17 -Wall -Wextra -Werror -I. -DESP_ARDUINO_VERSION_MAJOR=$core test.cpp -o "$exe"
 echo "Hostsimulation Arduino-ESP32 $core.x"
 "$exe"
done
