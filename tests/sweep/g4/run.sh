#!/bin/bash
# usage: run.sh name   (compiles h_name.cpp and runs it)
cd "$(dirname "$0")"
g++ -std=c++20 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=undefined -I$(dirname "$0")/../../.. h_$1.cpp -o bin_$1 2>&1 | grep -E "error|warning: unused" | head -20
./bin_$1
