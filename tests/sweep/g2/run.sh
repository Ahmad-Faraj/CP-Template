#!/bin/bash
# usage: ./run.sh name  (compiles name.cpp with sanitizers and runs it)
cd "$(dirname "$0")"
g++ -std=c++20 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=undefined -o "$1" "$1.cpp" 2>&1 | grep -E "error|warning: unused" | head -20
shift_name=$1; shift
UBSAN_OPTIONS=print_stacktrace=1 timeout 600 ./"$shift_name" "$@"
echo "exit=$?"
