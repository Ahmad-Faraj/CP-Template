#!/usr/bin/env python3
"""Inventory evidence and rerun independent tests for templates without a recorded judge pass.

Run from anywhere: python3 -B tools/verify_remaining.py [--run] [--filter Stem]
Records source hashes, test hashes, exact commands and results. A timeout is not a WA.
"""
import argparse
import hashlib
import json
import os
import re
import subprocess
import tempfile
import time
from pathlib import Path

from verification import evidence_status

ROOT = Path(__file__).resolve().parent.parent
DEST = ROOT / "verification"


def digest(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()


def inventory():
    evidence = evidence_status(ROOT)
    templates = {p.resolve(): p for p in sorted(ROOT.glob("[0-9][0-9]_*/*.cpp"))}
    tests = {p: [] for p in templates}
    stale = []
    for test in sorted((ROOT / "tests").rglob("*.cpp")):
        for inc in re.findall(r'^\s*#include\s+"([^"]+)"', test.read_text(), re.M):
            candidates = [(test.parent / inc).resolve(), (ROOT / inc).resolve()]
            target = next((p for p in candidates if p in templates), None)
            if target:
                tests[target].append(str(test.relative_to(ROOT)))
            elif re.search(r"(?:^|/)\d\d_[^/]+/.*\.cpp$", inc):
                stale.append({"test": str(test.relative_to(ROOT)), "missing_include": inc})
    rows = []
    for path, source in templates.items():
        candidates = sorted(set(tests[path]), key=lambda t: ("/sweep/" in t, Path(t).stem != source.stem, t))
        rows.append({"template": str(source.relative_to(ROOT)), "sha256": digest(source),
                     "recorded_evidence": evidence.get(source.stem, "none"), "tests": candidates})
    return {"templates": rows, "stale_test_includes": stale}


def command(cmd, timeout, log):
    start = time.monotonic()
    env = dict(os.environ, ASAN_OPTIONS="detect_leaks=0", UBSAN_OPTIONS="halt_on_error=1")
    try:
        result = subprocess.run(cmd, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                timeout=timeout, env=env)
        output = result.stdout
        state = "pass" if result.returncode == 0 else "failed"
        code = result.returncode
    except subprocess.TimeoutExpired as e:
        state, code, output = "timeout", None, e.stdout or b""
    if output:
        log.write_bytes(output)
    elif log.exists():
        log.unlink()
    return {"status": state, "exit_code": code, "seconds": round(time.monotonic() - start, 3),
            "command": cmd, "log": str(log.relative_to(ROOT)) if output else None}


def run(row, work):
    name = Path(row["template"]).stem
    result = {"template": row["template"], "sha256": row["sha256"], "checks": {}}
    for label, define in [("plain", ""), ("intll", "#define int long long\n")]:
        wrapper = work / (name + "_" + label + ".cpp")
        wrapper.write_text('#include <bits/stdc++.h>\n' + define + '#include "' +
                           str(ROOT / row["template"]) + '"\nsigned main() {}\n')
        result["checks"][label + "_compile"] = command(
            ["g++", "-std=c++17", "-fsyntax-only", str(wrapper)], 60,
            DEST / "logs" / (name + "_" + label + "_compile.log"))
    if not row["tests"]:
        result["checks"]["independent_test"] = {"status": "missing"}
        return result
    # Prefer the dedicated harness; sweep harnesses explicitly define int long long themselves.
    test = ROOT / row["tests"][0]
    result["test"] = str(test.relative_to(ROOT))
    result["test_sha256"] = digest(test)
    standard = "c++20" if "/sweep/" in str(test) else "c++17"
    for mode, flags in [("optimized", ["-O2"]),
                        ("sanitized", ["-O1", "-g", "-fsanitize=address,undefined",
                                       "-fno-sanitize-recover=all", "-fno-omit-frame-pointer"])]:
        exe = work / (name + "_" + mode)
        cmd = ["g++", "-std=" + standard, "-I" + str(ROOT), *flags, str(test), "-o", str(exe)]
        built = command(cmd, 120, DEST / "logs" / (name + "_" + mode + "_build.log"))
        result["checks"][mode + "_build"] = built
        if built["status"] == "pass":
            result["checks"][mode] = command([str(exe)], 120, DEST / "logs" / (name + "_" + mode + ".log"))
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", action="store_true")
    parser.add_argument("--filter", default="")
    args = parser.parse_args()
    DEST.mkdir(exist_ok=True)
    (DEST / "logs").mkdir(exist_ok=True)
    inv = inventory()
    (DEST / "inventory.json").write_text(json.dumps(inv, indent=2) + "\n")
    todo = [r for r in inv["templates"] if (args.filter or r["recorded_evidence"] not in {"online AC", "official data"})
            and args.filter in r["template"]]
    print(f'{len(inv["templates"])} active templates; {len(todo)} in this remaining-evidence selection', flush=True)
    print('Missing independent harnesses:', [r["template"] for r in todo if not r["tests"]], flush=True)
    if not args.run:
        return
    with tempfile.TemporaryDirectory(prefix="cp-verify-") as tmp:
        for i, row in enumerate(todo, 1):
            dest = DEST / (Path(row["template"]).stem + ".json")
            if dest.exists():
                old = json.loads(dest.read_text())
                if old.get("sha256") == row["sha256"] and old.get("test") in row["tests"] and \
                   old.get("test_sha256") == digest(ROOT / old["test"]) and \
                   {"plain_compile", "intll_compile", "optimized", "sanitized"} <= old["checks"].keys() and \
                   all(v["status"] == "pass" for v in old["checks"].values()):
                    print(f'{i}/{len(todo)} cached PASS {row["template"]}', flush=True)
                    continue
            result = run(row, Path(tmp))
            dest.write_text(json.dumps(result, indent=2) + "\n")
            print(f'{i}/{len(todo)} {row["template"]}: ' +
                  ', '.join(k + '=' + v["status"] for k, v in result["checks"].items()), flush=True)


if __name__ == "__main__":
    main()
