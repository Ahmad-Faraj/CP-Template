"""Notebook badges describe recorded evidence, not a guarantee of correctness."""
import re
import json
import hashlib
from pathlib import Path


def evidence_status(root):
    root = Path(root)
    status = {}
    readme = root / "README.md"
    if readme.exists():
        for name, mark in re.findall(r"\[([^\]]+)\]\([^)]+\.cpp\)( [✓⚠])?", readme.read_text()):
            status[name] = "local tests" if mark else ""
    for example in sorted((root / "examples").glob("[0-9][0-9]_*/*.cpp")):
        header = "\n".join(example.read_text().splitlines()[:12])
        if re.search(r"// Verified: (?:Codeforces|CSES|AtCoder|SPOJ|UVa) AC https?://", header):
            status[example.stem] = "online AC"
        elif re.search(r"// Verified: .*official data, all \d+ tests AC", header):
            status[example.stem] = "official data"
    # Fresh official runs are bound to the exact source hash and keep their scope in the record.
    for record in sorted((root / "verification" / "official").glob("*.json")):
        data = json.loads(record.read_text())
        source = root / data["template"]
        if (data.get("status") == "pass" and data.get("official_input_count", 0) > 0
                and len(data.get("cases", [])) == data["official_input_count"]
                and source.exists()
                and hashlib.sha256(source.read_bytes()).hexdigest() == data["source_sha256"]):
            if status.get(source.stem) != "online AC":
                status[source.stem] = "official data"
    for record in sorted((root / "verification" / "online").glob("*.json")):
        data = json.loads(record.read_text())
        source = root / data["template"]
        if (data.get("status") == "AC" and source.exists()
                and hashlib.sha256(source.read_bytes()).hexdigest() == data["source_sha256"]):
            status[source.stem] = "online AC"
    return status
