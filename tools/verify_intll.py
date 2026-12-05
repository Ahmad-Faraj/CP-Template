#!/usr/bin/env python3
"""Supplement dedicated harnesses with runtime checks after #define int long long.

Sweep harnesses already use that macro. A harness compilation failure is recorded separately.
"""
import json
import tempfile
from pathlib import Path

from verify_remaining import ROOT, DEST, command, digest


def main():
    with tempfile.TemporaryDirectory(prefix="cp-intll-") as tmp:
        for record in sorted(DEST.glob("*.json")):
            if record.stem == "inventory":
                continue
            data = json.loads(record.read_text())
            if "test" not in data or "/sweep/" in data["test"]:
                continue
            test = ROOT / data["test"]
            if (data["checks"].get("intll_runtime", {}).get("status") == "pass"
                    and data.get("test_sha256") == digest(test)):
                continue
            wrapper = Path(tmp) / (record.stem + ".cpp")
            wrapper.write_text('#include <bits/stdc++.h>\n#define int long long\n'
                               '#define main cp_verify_test_main\n#include "' + str(test) +
                               '"\n#undef main\n#undef int\nsigned main(){return cp_verify_test_main();}\n')
            exe = wrapper.with_suffix("")
            build = command(["g++", "-std=c++17", "-O2", "-I" + str(ROOT), str(wrapper), "-o", str(exe)],
                            120, DEST / "logs" / (record.stem + "_intll_test_build.log"))
            data["checks"]["intll_harness_build"] = build
            if build["status"] == "pass":
                data["checks"]["intll_runtime"] = command([str(exe)], 120,
                                                         DEST / "logs" / (record.stem + "_intll_test.log"))
            data["test_sha256"] = digest(test)
            record.write_text(json.dumps(data, indent=2) + "\n")
            print(record.stem, {k: v["status"] for k, v in data["checks"].items() if k.startswith("intll")}, flush=True)


if __name__ == "__main__":
    main()
