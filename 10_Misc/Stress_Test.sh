#!/usr/bin/env bash
# Stress Test: run gen -> brute and sol on random tests until the outputs differ, then print it.
# Use when: WA with no idea why, you have a slow but surely correct brute force, before submitting
#           a tricky greedy / DP.
# Usage: put gen.cpp, brute.cpp, sol.cpp next to this script, then
#        bash Stress_Test.sh [tests=1000]
#        gen.cpp reads the seed from argv[1] (mt19937 rng(atoi(argv[1]))) and prints one test.
# Handles: runtime errors and timeouts (5 s) in either program, whitespace-only differences
#          (ignored), stops at the first failing test and keeps it in in.txt.
# Time: tests * (gen + brute + sol)
# Indexing: seeds 1..tests
# Note: answers with several valid outputs need a checker: replace the diff line with
#       ./checker in.txt out_sol.txt (EDIT).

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
