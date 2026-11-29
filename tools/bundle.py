#!/usr/bin/env python3
"""Inline local #include "..." files into one submittable .cpp.

usage: python3 tools/bundle.py examples/07_Math/CRT.cpp [--judge] > submit.cpp
  --judge  also drop the #ifndef ONLINE_JUDGE ... #endif block (freopen), for judges that do not
           define ONLINE_JUDGE
"""
import re
import sys
from pathlib import Path

INC = re.compile(r'^\s*#\s*include\s+"([^"]+)"')
SKIP_AFTER_FIRST = {"#include <bits/stdc++.h>", "using namespace std;"}


def bundle(path, seen, emitted, out):
    path = path.resolve()
    if path in seen:
        return
    seen.add(path)
    for line in path.read_text().splitlines():
        m = INC.match(line)
        if m:
            bundle(path.parent / m.group(1), seen, emitted, out)
            continue
        key = line.strip()
        if key in SKIP_AFTER_FIRST:
            if key in emitted:
                continue
            emitted.add(key)
        out.append(line)


def drop_local_io(lines):
    res, skip = [], 0
    for line in lines:
        s = line.strip()
        if s.startswith("#ifndef ONLINE_JUDGE"):
            skip = 1
            continue
        if skip:
            if s.startswith("#if"):
                skip += 1
            elif s.startswith("#endif"):
                skip -= 1
            continue
        res.append(line)
    return res


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if len(args) != 1:
        sys.exit(__doc__)
    out = []
    bundle(Path(args[0]), set(), set(), out)
    if "--judge" in sys.argv:
        out = drop_local_io(out)
    text = "\n".join(out)
    text = re.sub(r"\n{3,}", "\n\n", text)
    print(text.rstrip() + "\n", end="")


if __name__ == "__main__":
    main()
