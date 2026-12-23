#!/usr/bin/env sh
set -eu
cd "$(dirname "$0")"
arduino-cli compile --fqbn arduino:avr:uno --warnings all --export-binaries Motion_Sense
