#!/bin/bash
# compiles each file in the list alone and with #define int long long
W=$(dirname "$0")/../../..
D=$(dirname "$(readlink -f "$0")")
for f in "$@"; do
  printf '#include <bits/stdc++.h>\nusing namespace std;\n#define int long long\n#include "%s"\nsigned main(){}\n' "$W/$f" > $D/_w.cpp
  e=$(g++ -std=c++20 -fsyntax-only $D/_w.cpp 2>&1 | grep error | head -3); [ -n "$e" ] && echo "FAIL define $f: $e"
  printf '#include "%s"\nint main(){}\n' "$W/$f" > $D/_a.cpp
  e=$(g++ -std=c++20 -fsyntax-only $D/_a.cpp 2>&1 | grep error | head -3); [ -n "$e" ] && echo "FAIL alone $f: $e"
done; echo done
