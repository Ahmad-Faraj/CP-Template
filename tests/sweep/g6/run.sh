#!/bin/bash
# usage: run.sh name   (compiles S/name.cpp with sanitizers and runs it)
S=$(dirname "$0")
g++ -std=c++20 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=undefined -I$(dirname "$0")/../../.. -o $S/bin_$1 $S/$1.cpp 2>&1 | grep -E "error|warning: unused" | head -20
timeout 300 $S/bin_$1
echo "exit=$?"
