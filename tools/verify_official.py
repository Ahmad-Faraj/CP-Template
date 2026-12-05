#!/usr/bin/env python3
"""Run the checked-in adapters against saved official Library Checker input/output files.

Correctness and timing are separate fields. These are local runs, not online ACs.
"""
import hashlib
import argparse
import json
import subprocess
import tempfile
import time
import tomllib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BASE = ROOT.parent / "acpc-2026-research/refs/library-checker-problems"
DEST = ROOT / "verification/official"


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--filter", default="")
    args = parser.parse_args()
    jobs = json.loads((ROOT / "verification/adapters/manifest.json").read_text())
    DEST.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="cp-official-") as tmp:
        for job in jobs:
            if args.filter not in job["template"]:
                continue
            template, adapter = ROOT / job["template"], ROOT / job["adapter"]
            problem = BASE / job["problem"]
            files = sorted((problem / "in").glob("*.in"))
            record = {**job, "source_sha256": sha(template), "adapter_sha256": sha(adapter),
                      "scope": "operations used by the adapter, under #define int long long",
                      "official_input_count": len(files), "cases": []}
            if not files:
                record["status"] = "missing_data"
            else:
                limit = tomllib.loads((problem / "info.toml").read_text())["timelimit"]
                record["official_time_limit_seconds"] = limit
                exe = Path(tmp) / template.stem
                build = subprocess.run(["g++", "-std=c++17", "-O2", "-I" + str(ROOT), str(adapter),
                                        "-o", str(exe)], capture_output=True, timeout=120)
                record["build_exit_code"] = build.returncode
                if build.returncode:
                    record["status"] = "build_failed"
                    record["diagnostic"] = build.stderr.decode(errors="replace")
                else:
                    for inp in files:
                        answer = problem / "out" / inp.with_suffix(".out").name
                        case = {"input": inp.name}
                        if not answer.exists():
                            case["status"] = "missing_answer"
                        else:
                            start = time.monotonic()
                            try:
                                with inp.open("rb") as stream:
                                    run = subprocess.run([str(exe)], stdin=stream, stdout=subprocess.PIPE,
                                                         stderr=subprocess.PIPE, timeout=120)
                                case["seconds"] = round(time.monotonic() - start, 4)
                                case["exceeds_official_time_limit"] = case["seconds"] > limit
                                case["status"] = ("pass" if run.returncode == 0 and
                                                  run.stdout.split() == answer.read_bytes().split()
                                                  else "wrong_output" if run.returncode == 0 else "runtime_error")
                                if case["status"] != "pass":
                                    case["diagnostic"] = run.stderr.decode(errors="replace")[:4000]
                            except subprocess.TimeoutExpired:
                                case["status"] = "execution_timeout_inconclusive"
                        record["cases"].append(case)
                    record["status"] = "pass" if all(c["status"] == "pass" for c in record["cases"]) else "incomplete"
            (DEST / (template.stem + ".json")).write_text(json.dumps(record, indent=2) + "\n")
            print(template.stem, record["status"],
                  f'{sum(c["status"] == "pass" for c in record["cases"])}/{len(files)}', flush=True)


if __name__ == "__main__":
    main()
