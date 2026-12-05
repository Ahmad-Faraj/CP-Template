"""Notebook badges describe recorded evidence, not a guarantee of correctness."""
import re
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
    return status
