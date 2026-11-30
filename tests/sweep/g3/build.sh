#!/bin/bash
# usage: build.sh name  -> compiles name.cpp with sanitizers into name
cd "$(dirname "$0")"
g++ -std=c++20 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=undefined -I$(dirname "$0")/../../.. "$1.cpp" -o "$1" 2>&1 | grep -E 'error|warning: unused' | head -20
