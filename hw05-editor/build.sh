#!/usr/bin/env bash
cd "$(dirname "$0")" || exit 1
cmake -B build && cmake --build build
