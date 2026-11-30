#!/usr/bin/env bash
# What: runs your solution and a slow but surely correct brute force on random tests until their
#       outputs differ, then prints that test (kept in in.txt), expected and actual output.
#       A crash or a 5 s timeout also stops it; whitespace differences are ignored.
# Use when:
#   - WA and no idea why, and a brute force is easy to write
#   - before submitting a tricky greedy / DP
# Usage: gen.cpp, brute.cpp, sol.cpp next to this script; bash Stress_Test.sh [tests=1000]
#        gen.cpp takes the seed in argv[1] (mt19937 rng(atoi(argv[1]))) and prints one test
# Note: several valid outputs: replace the diff line with ./checker in.txt out_sol.txt (EDIT).

set -u
TESTS=${1:-1000}
for f in gen brute sol; do
    g++ -std=c++20 -O2 -o "$f" "$f.cpp" || { echo "compile error in $f.cpp"; exit 1; }
done

for ((i = 1; i <= TESTS; i++)); do
    ./gen "$i" > in.txt
    if ! timeout 5 ./brute < in.txt > out_brute.txt; then
        echo "brute crashed or timed out on seed $i"; cat in.txt; exit 1
    fi
    if ! timeout 5 ./sol < in.txt > out_sol.txt; then
        echo "sol crashed or timed out on seed $i"; echo "--- input"; cat in.txt; exit 1
    fi
    if ! diff -w -q out_brute.txt out_sol.txt > /dev/null; then # EDIT: checker here
        echo "WRONG on seed $i"
        echo "--- input";    cat in.txt
        echo "--- expected"; cat out_brute.txt
        echo "--- got";      cat out_sol.txt
        exit 1
    fi
    (( i % 100 == 0 )) && echo "passed $i"
done
echo "all $TESTS passed"
