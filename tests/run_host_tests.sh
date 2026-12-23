#!/usr/bin/env sh
set -eu
cd "$(dirname "$0")/.."
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
CXX="${CXX:-c++}"
"$CXX" -std=c++11 -Wall -Wextra -Werror tests/test_counter.cpp -o "$TMP/test"
"$TMP/test"
"$CXX" -std=c++11 -Wall -Wextra -Werror -Itests/mocks -x c++ firmware/Motion_Sense/Motion_Sense.ino tests/smoke.cpp -o "$TMP/smoke"
"$TMP/smoke"
echo "PASS: full sketch host syntax/link/smoke test with simulated Arduino/LCD API; not an AVR target build."
