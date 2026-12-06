"""Record recoverable origins without treating reference similarity as attribution.

This does not run algorithm tests or upgrade notebook evidence badges.
"""
import hashlib
import json
import re
import subprocess
from collections import Counter
from pathlib import Path
from urllib.parse import quote

from verification import evidence_status

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "verification" / "provenance"
REFS = ROOT.parent / "acpc-2026-research" / "refs"
REPO = "https://github.com/Ahmad-Faraj/CP-Template"
LIBS = {
    "kactl": ("kth-competitive-programming_kactl", "kth-competitive-programming/kactl", "*.h"),
    "shohag": ("ShahjalalShohag_code-library", "ShahjalalShohag/code-library", "*.cpp"),
    "acl": ("atcoder_ac-library", "atcoder/ac-library", "*.hpp"),
    "cp-algorithms": ("cp-algorithms", "cp-algorithms/cp-algorithms", "*.md"),
    "library-checker": ("library-checker-problems", "yosupo06/library-checker-problems", "__no_corpus_scan__"),
    "owner": ("__owner__", "Ahmad-Faraj/CP-Template", "__no_corpus_scan__"),
}


def git(*args, cwd=ROOT):
    return subprocess.check_output(["git", *args], cwd=cwd, text=True)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def tokens(text):
    # Keep strings/chars intact while removing comments. Do not erase aliases,
    # macros, type names or identifiers: these can change actual semantics.
    parts = re.findall(
        r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|//[^\n]*|/\*[\s\S]*?\*/'
        r'|[A-Za-z_][A-Za-z_0-9]*|[0-9][A-Za-z_0-9.\']*'
        r'|>>=|<<=|->\*|\.\.\.|::|->|\+\+|--|&&|\|\||<<|>>|<=|>=|==|!='
        r'|\+=|-=|\*=|/=|%=|&=|\|=|\^=|[^\s]', text)
    return tuple(x for x in parts if not x.startswith(("//", "/*")))


def archive_rows():
    rows = {}
    # Only the replacement/new-template sections assert origins. The earlier
    # discard list and later unverified candidate section are not live sources.
    active = False
    for line in (ROOT / "archive/README.md").read_text().splitlines():
        if line.startswith("## "):
            active = line.startswith(("## replaced/", "## New templates"))
        if active and line.startswith("| "):
            cells = [x.strip() for x in line.strip("|").split("|")]
            if len(cells) == 3 and cells[0] not in ("Template", "---"):
                for stem in cells[0].split(", "):
                    rows[stem] = {"origin": cells[1], "changes": cells[2]}
    return rows


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    reviews = json.loads((OUT / "reviews.json").read_text())
    legacy_path = OUT / "legacy.json"
    legacy = json.loads(legacy_path.read_text()) if legacy_path.exists() else None
    legacy_by_path = {r["template"]: r for r in legacy["records"]} if legacy else {}
    if legacy:
        for doc in legacy["documents"].values():
            if sha(Path(doc["path"]).read_bytes()) != doc["sha256"]:
                raise RuntimeError("Older research changed; rerun recover_legacy_sources.py first")
    status = evidence_status(ROOT)
    archive = archive_rows()
    libs, exact = {}, {}
    for key, (directory, remote, pattern) in LIBS.items():
        path = ROOT if key == "owner" else REFS / directory
        commit = git("rev-parse", "HEAD", cwd=path).strip()
        if key == "owner":
            pinned = {ref["commit"] for review in reviews.values()
                      for ref in review["references"] if ref["library"] == "owner"}
            if len(pinned) != 1:
                raise RuntimeError("Owner reference revisions must share a pinned base")
            commit = pinned.pop()
        elif git("status", "--porcelain", "--untracked-files=no", cwd=path).strip():
            raise RuntimeError(f"Reference checkout has tracked modifications: {path}")
        libs[key] = {"commit": commit, "repository": f"https://github.com/{remote}", "checkout": str(path)}
        for source in path.rglob(pattern):
            if ".git" in source.parts:
                continue
            text = source.read_text(errors="replace")
            candidates = re.findall(r"```(?:cpp|c\+\+|\{\.cpp[^}]*\})[^\n]*\n(.*?)```", text, re.S) if key == "cp-algorithms" else [text]
            for candidate in candidates:
                normalized = tokens(candidate)
                if len(normalized) < 150:
                    continue
                exact.setdefault(normalized, []).append({"library": key, "path": str(source.relative_to(path)),
                    "url": f"https://github.com/{remote}/blob/{commit}/{quote(str(source.relative_to(path)))}"})

    records = []
    for p in sorted(ROOT.glob("[0-9][0-9]_*/*.cpp")):
        rel = str(p.relative_to(ROOT))
        # --follow recovers renames as well as the numbered-folder move.
        history = git("log", "--follow", "--format=@@%H", "--name-only", "--", rel)
        blocks = [b.strip().splitlines() for b in history.split("@@")[1:]]
        first = blocks[-1]
        commit = first[0]
        paths = [x for x in first[1:] if x]
        original_path = paths[-1]
        original = subprocess.check_output(["git", "show", f"{commit}:{original_path}"], cwd=ROOT)
        current = p.read_bytes()
        recovered = legacy_by_path.get(rel)
        if legacy and (not recovered or recovered["source_sha256"] != sha(current)):
            raise RuntimeError(f"Stale legacy record; rerun recover_legacy_sources.py: {rel}")
        normalized = tokens(current.decode())
        matches = exact.get(normalized, [])
        documented = archive.get(p.stem)
        # Historical archive names changed after the replacement audit.
        if p.stem == "Small_To_Large":
            documented = archive.get("DSU_On_Tree_2 (now Small_To_Large)")
        review = reviews.get(p.stem)
        if review:
            review = json.loads(json.dumps(review))
            if review["source_sha256"] != sha(current):
                raise RuntimeError(f"Source changed since manual comparison: {rel}")
            for ref in review["references"]:
                lib = libs[ref["library"]]
                local = Path(lib["checkout"]) / ref["path"]
                if not local.is_file():
                    raise RuntimeError(f"Missing reviewed reference {local}")
                if ref["commit"] != lib["commit"] or ref["sha256"] != sha(local.read_bytes()):
                    raise RuntimeError(f"Reference changed since manual comparison: {local}")
                if ref["library"] == "owner":
                    pinned_bytes = subprocess.check_output(["git", "show", f'{ref["commit"]}:{ref["path"]}'], cwd=ROOT)
                    if sha(pinned_bytes) != ref["sha256"]:
                        raise RuntimeError(f"Owner reference differs from pinned revision: {local}")
                ref["sha256"] = sha(local.read_bytes())
                ref["url"] = f'{lib["repository"]}/blob/{lib["commit"]}/{quote(ref["path"])}'
                ref["commit"] = lib["commit"]
        records.append({
            "template": rel, "source_sha256": sha(current), "test_evidence": status.get(p.stem) or "none",
            "earliest_recoverable_revision": {"commit": commit, "path": original_path,
                "sha256": sha(original), "url": f"{REPO}/blob/{commit}/{quote(original_path)}"},
            "changed_since_earliest_revision": normalized != tokens(original.decode(errors="replace")),
            "documented_lineage": documented,
            "full_file_exact_reference_matches": matches,
            "review": review,
            "recovered_historical_attributions": recovered["historical_attributions"] if recovered else [],
            "expansion_source_notes": recovered.get("coverage_source_notes", []) if recovered else [],
            "supplemental_local_source_note": recovered.get("supplemental_local_source_note") if recovered else None,
            "older_research_mentions": len(recovered["research_mentions"]) if recovered else 0,
            "history_diff": (recovered.get("pre_restructure_revision") or {}).get("diff") if recovered else None,
            "source_assurance": "exact reference match" if matches else (
                "reviewed source comparison" if review else (
                    "historical source recovered; current code adapted" if recovered and recovered["historical_attributions"] else (
                    "expansion source ledger recovered" if recovered and recovered.get("coverage_source_notes") else (
                    "local lineage recovered; not independent upstream" if recovered and recovered.get("supplemental_local_source_note") else (
                    "archived origin claim; comparison pending" if documented else "external origin not recorded"))))),
        })
    if len(records) != len({r["template"] for r in records}):
        raise RuntimeError("Duplicate records")
    if set(reviews) - {Path(r["template"]).stem for r in records}:
        raise RuntimeError("Review without active template")
    counts = Counter(r["source_assurance"] for r in records)
    summary = {"templates": len(records), "source_assurance": dict(counts),
        "documented_lineage_records": sum(bool(r["documented_lineage"]) for r in records),
        "reviewed_comparisons": sum(bool(r["review"]) for r in records),
        "legacy_recovery": legacy["counts"] if legacy else None,
        "policy": "Reference comparison is not proof of historical authorship. No test badge upgrades.",
        "libraries": libs, "records": records}
    (OUT / "audit.json").write_text(json.dumps(summary, indent=2) + "\n")
    lines = ["# Template source audit", "",
        "All active templates are listed below. Git history is recoverable lineage, not independent verification.",
        "An archived origin claim is preserved as a claim; it does not establish an unchanged implementation.",
        "A reviewed comparison records what matches and what changed. Existing tests remain necessary.",
        "No template badges or algorithms were changed by this audit.", "",
        "The [older-resource follow-up](LEGACY.md) recovers the previously omitted teammate/coach attributions,",
        "pins the repository revisions used by that research and links diffs against pre-restructure code.",
        "Historical attribution and mechanical code comparison are separate from the manual comparisons below.", "",
        "Correction to the first audit: briefs/coverage_notes_*.md contains source-used records for 142 active",
        "expansion templates. Missing citations in template headers did not mean those source notes were absent.",
        "The follow-up preserves the distinctions between named code, idea-based rewrites and standard theory.", "",
        f"Templates: **{len(records)}**. Archived lineage notes: **{summary['documented_lineage_records']}**.",
        "Whole-file token comparisons are a diagnostic only: includes, aliases and identifiers are retained.",
        "Different wrappers can prevent whole-file matches without changing the underlying algorithm.",
        "The detailed manual comparisons below assess those adaptations; absence of a comparison is not a failing test.", "",
        "| Source result | Count |", "|---|---:|"]
    for key, count in sorted(counts.items()):
        lines.append(f"| {key} | {count} |")
    lines += ["", "## Reviewed comparisons", "",
        "These comparisons establish algorithm relationships and list the differences. They do not invent provenance.",
        "Sources are pinned in audit.json; statuses below describe upstream evidence, not an AC of every local method.", ""]
    for r in records:
        review = r["review"]
        if not review:
            continue
        lines += [f"### {Path(r['template']).stem}", "", f"Relationship: {review['relationship']}", "",
            "References: " + "; ".join(f'[{x["library"]}: {x["path"]}]({x["url"]})' for x in review["references"]), "",
            f"Upstream evidence: {review['upstream_evidence']}", "",
            f"Changes / scope: {review['differences']}", "",
            f"Conclusion: {review['conclusion']}", ""]
    lines += ["## Every active template", "",
        "For files without a reviewed upstream comparison, unchanged upstream logic has not been established.",
        "The original revision links identify what can actually be recovered; they are not claims of an external source.", "",
        "| Template | Existing tests | Archived source note | Source comparison | Earliest recovered revision |",
        "|---|---|---|---|---|"]
    for r in records:
        p = Path(r["template"])
        origin = r["documented_lineage"]["origin"] if r["documented_lineage"] else "Not recorded"
        if r["recovered_historical_attributions"]:
            origin += "; historical: " + ", ".join(sorted({x["author"] for x in r["recovered_historical_attributions"]}))
        if r["expansion_source_notes"]:
            origin = "; ".join(x["source_used"].replace("|", "&#124;") for x in r["expansion_source_notes"])
        if r["supplemental_local_source_note"]:
            n = r["supplemental_local_source_note"]
            origin = f'Local source note: {n["document"]}:{n["line"]}'
        first = r["earliest_recoverable_revision"]
        lines.append(f'| [{p.stem}](../../{r["template"]}) | {r["test_evidence"]} | {origin.replace("|", "/")} | {r["source_assurance"]} | [{first["commit"][:7]}]({first["url"]}) |')
    (OUT / "README.md").write_text("\n".join(lines) + "\n")
    print(json.dumps({k: summary[k] for k in ("templates", "source_assurance", "documented_lineage_records", "reviewed_comparisons")}, indent=2))


if __name__ == "__main__":
    main()
