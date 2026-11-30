#!/bin/bash
# usage: run.sh name  (compiles name.cpp with sanitizers and runs)
cd "$(dirname "$0")"
g++ -std=c++20 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=undefined -I. -o bin_$1 $1.cpp 2> err_$1.txt || { echo "COMPILE FAIL $1"; head -30 err_$1.txt; exit 1; }
timeout 300 ./bin_$1 > out_$1.txt 2>&1; rc=$?
echo "$1 rc=$rc: $(tail -3 out_$1.txt)"
