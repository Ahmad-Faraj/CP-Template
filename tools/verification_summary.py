#!/usr/bin/env python3
"""Validate fresh verification records and write a concise machine-readable summary."""
import hashlib
import json
from collections import Counter
from pathlib import Path

from verification import evidence_status

ROOT = Path(__file__).resolve().parent.parent
DEST = ROOT / "verification"


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    records, problems = [], []
    required = {"plain_compile", "intll_compile", "optimized", "sanitized"}
    for path in sorted(DEST.glob("*.json")):
        data = json.loads(path.read_text())
        if "checks" not in data:
            continue
        records.append(data)
        if data["sha256"] != digest(ROOT / data["template"]):
            problems.append([data["template"], "stale source hash"])
        if data["test_sha256"] != digest(ROOT / data["test"]):
            problems.append([data["template"], "stale harness hash"])
        if not required <= data["checks"].keys():
            problems.append([data["template"], "required check missing"])
        if "/sweep/" not in data["test"] and "intll_runtime" not in data["checks"]:
            problems.append([data["template"], "dedicated harness needs long-long runtime check"])
        for kind, result in data["checks"].items():
            if result["status"] != "pass":
                problems.append([data["template"], kind, result["status"]])
    official = [json.loads(p.read_text()) for p in sorted((DEST / "official").glob("*.json"))]
    expected = set(json.loads((DEST / "selection.json").read_text())["templates"])
    actual = {d["template"] for d in records}
    for missing in sorted(expected - actual):
        problems.append([missing, "verification record missing"])
    for data in official:
        if data["status"] != "pass" or digest(ROOT / data["template"]) != data["source_sha256"]:
            problems.append([data["template"], "official data failed or stale"])
    online = [json.loads(p.read_text()) for p in sorted((DEST / "online").glob("*.json"))]
    for data in online:
        if digest(ROOT / data["template"]) != data["source_sha256"]:
            problems.append([data["template"], "online verdict is for an older source"])
    statuses = evidence_status(ROOT)
    sources = list(ROOT.glob("[0-9][0-9]_*/*.cpp"))
    summary = {
        "active_templates": len(sources), "fresh_local_harnesses": len(records),
        "all_fresh_checks_pass": not problems, "problems": problems,
        "extra_long_long_harness_runs": sum("intll_runtime" in r["checks"] for r in records),
        "fresh_official_datasets": len(official),
        "fresh_official_cases": sum(len(r["cases"]) for r in official),
        "fresh_online_accepted": online,
        "notebook_evidence_counts": dict(Counter(statuses.get(p.stem, "none") for p in sources)),
        "scope": "Local harnesses check the assertions they contain; official adapters and online ACs cover their stated uses. No universal correctness guarantee.",
        "timing_policy": "Known time-limit failures retained separately; no performance-only optimizations.",
    }
    (DEST / "summary.json").write_text(json.dumps(summary, indent=2) + "\n")
    print(json.dumps({k: v for k, v in summary.items() if k != "fresh_online_accepted"}, indent=2))
    if problems:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
