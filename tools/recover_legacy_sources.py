"""Recover old source claims and measure shared code, without declaring correctness.

Run before audit_provenance.py. The old research is itself read-only analysis,
not independent judge evidence. Shared code never upgrades a test badge.
"""
import difflib
import json
import re
import subprocess
from pathlib import Path
from urllib.parse import quote

from audit_provenance import ROOT, OUT, REFS, REPO, git, sha, tokens

RESEARCH = ROOT.parent / "acpc-2026-research" / "template-research"
BRIEFS = ROOT.parent / "acpc-2026-research" / "briefs"
REPOS = {
    "Mazen": ("Mazen-Ghanaym_CP-Templates", "Mazen-Ghanaym/CP-Templates", "2a9c537"),
    "abowahbaz": ("abowahbaz_CP-Templates", "abowahbaz/CP-Templates", "20bdf8e"),
    "7oSkaaa": ("7oSkaaa_CP-Templates", "7oSkaaa/CP-Templates", "865361d"),
    "Hamza": ("HamzaHassanain_CP_Templates", "HamzaHassanain/CP_Templates", "35ebd61"),
}
# Paths are selected by topic within the author named by the old research.
# They are comparisons, not claims that the current file is an unchanged copy.
PATHS = {
    "Mazen": {
        "Segment_Tree": ["Data_Structures/Segment_Tree.cpp"],
        "Segment_Tree_Lazy": ["Data_Structures/Lazy_Segment_Tree.cpp"],
        "Segment_Tree_Dynamic": ["Data_Structures/Dynamic_Segment_Tree.cpp"],
        "Segment_Tree_Dynamic_2D": ["Data_Structures/2D_Dynamic_Segment_Tree.cpp"],
        "Segment_Tree_2D": ["Data_Structures/2D_Segment_Tree.cpp"],
        "Segment_Tree_Persistent": ["Data_Structures/Persistent_Segment_Tree.cpp"],
        "Merge_Sort_Tree": ["Data_Structures/Merge_Sort_Tree.cpp"],
        "SQRT_Decomposition": ["Data_Structures/SQRT_Decomposition.cpp"],
        "Sparse_Table": ["Data_Structures/Sparse_Table.cpp"],
        "MO": ["Query_Algorithms/MO's_algo.cpp"],
        "MO_On_Tree": ["Query_Algorithms/MO_on_tree_edges.cpp"],
        "FFT": ["Math/FFT.cpp"], "NTT": ["Math/NTT.cpp"],
        "NTT_Any_Mod": ["Math/NTT_With_any_MOD.cpp"],
        "KMP": ["String_Algorithms/KMP.cpp", "String_Algorithms/KMP2.cpp"],
        "Aho_Corasick": ["String_Algorithms/Aho_Corasick.cpp"],
        "Tree_Isomorphism": ["Tree_Algorithms/Tree_Isomorphism.cpp"],
        "Online_Bridges": ["Graph_Algorithms/Online_Bridges.cpp"],
        "DFS": ["Tree_Algorithms/DFS.cpp"],
        "Binary_Trie": ["Data_Structures/Binary_Trie.cpp"],
        "Bits": ["Bit_Operations/Bits.cpp"],
    },
    "abowahbaz": {
        "CRT": ["Math/CRT.cpp"], "Gaussian_Elimination": ["Math/Gaussian_Elimination.cpp"],
        "Euler_Phi": ["Math/Phi.cpp"], "Combinatorics": ["Math/Combinatorics.cpp"],
        "Exponentiation": ["Math/Exponentiation.cpp"],
        "DSU_Rollback": ["Graphs/DSU_Rollback.cpp"],
        "Convex_Hull": ["Geometry/Convex_Hull.cpp"], "Geometry_Lib": ["Geometry/Geometry.cpp"],
        "MST_Kruskal": ["Trees/Kruskal_MST.cpp"],
    },
    "7oSkaaa": {stem: ["print_template.cpp"] for stem in (
        "DSU", "Hashing", "Trie", "Coordinate_Compression", "Bases", "Extended_GCD", "Dijkstra", "MO_On_Tree")},
}
ALIASES = {"MO_On_Tree_Edges": "MO_On_Tree", "MO_On_Tree_Nodes": "MO_On_Tree", "KMP_2": "KMP"}


def blob(commit, path):
    return subprocess.check_output(["git", "show", f"{commit}:{path}"], cwd=ROOT)


def body_tokens(text):
    """Use the reusable region, excluding the usual contest prelude/driver.

    This is a heuristic for diagnostics only, not a C++ equivalence checker.
    """
    ts = tokens(text)
    start = 0
    for i, t in enumerate(ts):
        if t in ("struct", "class") and i + 2 < len(ts) and ts[i + 2] in ("{", ":"):
            start = i
            break
    end = len(ts)
    for i in range(start, len(ts) - 3):
        if ts[i] in ("void", "int", "signed", "int32_t") and ts[i + 1] in ("main", "solve") and ts[i + 2] == "(":
            end = i
            break
    return ts[start:end]


def compare(text, reference):
    a, b = body_tokens(text), body_tokens(reference)
    matcher = difflib.SequenceMatcher(None, a, b, autojunk=True)
    blocks = matcher.get_matching_blocks()
    long_blocks = [m for m in blocks if m.size >= 25]
    return {"target_tokens": len(a), "reference_tokens": len(b),
        "same_token_stream": a == b,
        "longest_identical_run": max((m.size for m in blocks), default=0),
        "tokens_in_runs_of_at_least_25": sum(m.size for m in long_blocks),
        "meaning": "Shared token runs support code relationships only; they do not prove provenance or correctness."}


def table_cells(line):
    cells, cell, code = [], "", False
    for ch in line.strip().strip("|"):
        if ch == "`":
            code = not code
        if ch == "|" and not code:
            cells.append(cell.strip())
            cell = ""
        else:
            cell += ch
    return cells + [cell.strip()]


def coverage_ledger(active, documents):
    entries = {}
    for p in sorted(BRIEFS.glob("coverage_notes_*.md")):
        key = f"briefs/{p.name}"
        documents[key] = {"path": str(p), "sha256": sha(p.read_bytes())}
        for number, line in enumerate(p.read_text().splitlines(), 1):
            if not line.startswith("|"):
                continue
            cells = table_cells(line)
            name = re.search(r"([A-Za-z_0-9]+)\.cpp", cells[0])
            if len(cells) < 3 or not name or name[1] not in active:
                continue
            source = cells[2]
            # Preserve what the author recorded, including "idea", "rewritten",
            # "standard" and "from knowledge". Never turn it into an unchanged copy.
            kind = ("idea / rewrite explicitly recorded" if re.search(r"idea|rewrit|not copied|from knowledge|derived", source, re.I)
                    else "named implementation recorded" if re.search(r"\.(?:cpp|hpp|h)\b|origin/normalize", source)
                    else "algorithm / formula attribution only")
            entries.setdefault(name[1], []).append({"document": key, "line": number,
                "source_used": source, "kind": kind,
                "scope": "Contemporaneous author note; not independent verification of current code."})
    return entries


def main():
    audit = json.loads((OUT / "audit.json").read_text())
    active = {Path(r["template"]).stem: r for r in audit["records"]}
    teammate_lines = (RESEARCH / "teammates.md").read_text().splitlines()
    documents = {}
    for name in ("teammates.md", "audit_01_05.md", "audit_06_10_other.md", "coverage.md"):
        p = RESEARCH / name
        documents[name] = {"path": str(p), "sha256": sha(p.read_bytes())}
    memory_root = Path("/home/faraj/.claude/projects/-home-faraj-code-cp/memory")
    for name in ("MEMORY.md", "cp-template-rules.md", "cp-template-realistic-edges.md"):
        p = memory_root / name
        if p.is_file():
            documents[f"memory/{name}"] = {"path": str(p), "sha256": sha(p.read_bytes())}
    for key, p in (("archive/README.md", ROOT / "archive/README.md"),
                   ("template_plan.md", ROOT.parent / "acpc-2026-research/template_plan.md")):
        documents[key] = {"path": str(p), "sha256": sha(p.read_bytes())}
    ledger = coverage_ledger(active, documents)

    repos = {}
    for name, (directory, remote, revision) in REPOS.items():
        p = REFS / directory
        expected = git("rev-parse", revision, cwd=p).strip()
        if git("rev-parse", "HEAD", cwd=p).strip() != expected or git("status", "--porcelain", cwd=p).strip():
            raise RuntimeError(f"Reference must be clean at the old research revision: {p}")
        repos[name] = {"checkout": str(p), "commit": expected, "repository": f"https://github.com/{remote}"}

    claims = {}
    group = None
    # Restrict extraction to the original source-attribution section. Later
    # suggestions of replacements must not turn into historical origin claims.
    for number, line in enumerate(teammate_lines, 1):
        if line.startswith("**Bugs in the owner's"):
            break
        for author in PATHS:
            if line.startswith(f"- **{author}.**"):
                group = author
        if group and (line.startswith("  - ") or line.startswith(f"- **{group}.**")):
            for word in re.findall(r"[A-Za-z_][A-Za-z_0-9]*", line):
                stem = ALIASES.get(word, word)
                if stem in active and stem in PATHS[group]:
                    claim = {"author": group, "document": "teammates.md", "line": number,
                        "quote": line.strip(), "scope": "Historical owner's file or merged predecessor; not automatically the current implementation.",
                        "reference_paths": PATHS[group][stem]}
                    if claim not in claims.setdefault(stem, []):
                        claims[stem].append(claim)

    # The older frozen-copy audit explicitly identifies these Gerges origins.
    other_lines = (RESEARCH / "audit_06_10_other.md").read_text().splitlines()
    for number, line in enumerate(other_lines, 1):
        if line.startswith("| gerges |"):
            for stem, path in {
                "Aho_Corasick_Dynamic": "other/gerges/Strings Algorithm/aho_corasick.cpp",
                "Hashing_2D": "other/gerges/Strings Algorithm/Hash_2D.cpp",
                "Hashing_Lazy_Segment_Tree": "other/gerges/Strings Algorithm/Hash_LazySegmentTree.cpp",
            }.items():
                if not (ROOT / path).exists():
                    # Names differ between the old table and the frozen tree.
                    if stem == "Aho_Corasick_Dynamic":
                        candidates = list((ROOT / "other/gerges").rglob("*Aho*"))
                        if len(candidates) != 1:
                            raise RuntimeError("Locate exact frozen dynamic Aho file")
                        path = str(candidates[0].relative_to(ROOT))
                claims[stem] = [{"author": "Gerges (frozen owner snapshot)", "document": "audit_06_10_other.md",
                    "line": number, "quote": line, "scope": "Historical source attribution, not independent judge evidence.", "frozen_path": path}]

    baseline = git("rev-parse", "1d07bf4").strip()
    ancestors = set(git("rev-list", baseline).splitlines())
    owner_pin = audit["libraries"]["owner"]["commit"]
    nv_pin = git("rev-parse", "origin/normalize-verify-templates").strip()
    nv_paths = git("ls-tree", "-r", "--name-only", nv_pin).splitlines()
    nv_codes = [(p, blob(nv_pin, p)) for p in nv_paths
                if p.endswith(".cpp") and not p.startswith(("tests/", "verify/", "other/", "tools/"))]
    # Resolve literal filenames from the old source ledger. A match is a named
    # comparison target, not evidence that it was copied unchanged.
    public_refs = {}
    for key in ("shohag", "kactl", "acl"):
        lib = audit["libraries"][key]
        root = Path(lib["checkout"])
        pattern = "*.cpp" if key == "shohag" else "*.h" if key == "kactl" else "*.hpp"
        public_refs[key] = [(p, p.read_bytes()) for p in root.rglob(pattern)
                            if ".git" not in p.parts and (key != "kactl" or "content" in p.parts)]
    records = []
    patchdir = OUT / "history_diffs"
    patchdir.mkdir(exist_ok=True)
    for stem, old in sorted(active.items()):
        rel = old["template"]
        current_bytes = (ROOT / rel).read_bytes()
        current = current_bytes.decode()
        history = git("log", "--follow", "--format=@@%H", "--name-only", "--", rel)
        blocks = [b.strip().splitlines() for b in history.split("@@")[1:]]
        pre = None
        for block in blocks:
            if block[0] in ancestors:
                paths = [p for p in block[1:] if p]
                oldpath = paths[-1]
                raw = blob(baseline, oldpath)
                text = raw.decode()
                pre = {"commit": baseline, "path": oldpath, "sha256": sha(raw),
                    "url": f"{REPO}/blob/{baseline}/{quote(oldpath)}",
                    "changed_code": tokens(text) != tokens(current)}
                if pre["changed_code"]:
                    patch = patchdir / f"{stem}.patch"
                    # Display diff: trim trailing whitespace so the saved old
                    # formatting does not introduce whitespace errors in this repo.
                    before = [x.rstrip() + "\n" for x in text.splitlines()]
                    after = [x.rstrip() + "\n" for x in current.splitlines()]
                    patch.write_text("".join(difflib.unified_diff(before, after,
                        fromfile=f"{baseline[:7]}/{oldpath}", tofile=rel)))
                    pre["diff"] = str(patch.relative_to(ROOT))
                break
        related = []
        for claim in claims.get(stem, []):
            for path in claim.get("reference_paths", [claim.get("frozen_path")]):
                if claim.get("frozen_path"):
                    source = ROOT / path
                    commit = owner_pin
                    data = subprocess.check_output(["git", "show", f"{commit}:{path}"], cwd=ROOT)
                    if data != source.read_bytes():
                        raise RuntimeError(f"Frozen reference changed: {source}")
                    url = f"{REPO}/blob/{commit}/{quote(path)}"
                else:
                    repo = repos[claim["author"]]
                    source = Path(repo["checkout"]) / path
                    data = source.read_bytes()
                    commit = repo["commit"]
                    url = f'{repo["repository"]}/blob/{commit}/{quote(path)}'
                text = data.decode(errors="replace")
                comparison = {"author": claim["author"], "path": path, "commit": commit,
                    "sha256": sha(data), "url": url, "current_comparison": compare(current, text)}
                if pre:
                    original = blob(baseline, pre["path"]).decode()
                    comparison["pre_restructure_comparison"] = compare(original, text)
                related.append(comparison)
        ledger_refs = []
        seen_refs = set()
        for entry in ledger.get(stem, []):
            source = entry["source_used"]
            names = re.findall(r'["`]([^"`\n]*\.(?:cpp|hpp|h))["`]', source)
            names += re.findall(r"[A-Za-z_0-9/.-]+\.(?:cpp|hpp|h)\b", source)
            for key, refs in public_refs.items():
                author_named = {"shohag": r"Shohag|Shahjalal", "kactl": r"KACTL", "acl": r"AtCoder|ACL"}[key]
                if not re.search(author_named, source, re.I):
                    continue
                for p, raw in refs:
                    if not any(p.name.casefold() == Path(name).name.casefold() for name in names):
                        continue
                    lib = audit["libraries"][key]
                    identity = (key, str(p))
                    if identity in seen_refs:
                        continue
                    seen_refs.add(identity)
                    relref = str(p.relative_to(lib["checkout"]))
                    ledger_refs.append({"library": key, "path": relref, "sha256": sha(raw), "commit": lib["commit"],
                        "url": f'{lib["repository"]}/blob/{lib["commit"]}/{quote(relref)}',
                        "comparison": compare(current, raw.decode(errors="replace")), "document": entry["document"], "line": entry["line"]})
            for path in re.findall(r"origin/normalize-verify-templates[: ]+([A-Za-z_0-9/.-]+\.cpp)", source):
                if path not in nv_paths:
                    continue
                identity = ("normalize", path)
                if identity in seen_refs:
                    continue
                seen_refs.add(identity)
                raw = blob(nv_pin, path)
                ledger_refs.append({"library": "normalize (local candidate)", "path": path, "sha256": sha(raw),
                    "commit": nv_pin, "url": f"{REPO}/blob/{nv_pin}/{quote(path)}", "comparison": compare(current, raw.decode()),
                    "document": entry["document"], "line": entry["line"]})
        mentions = []
        pattern = re.compile(r"(?<![A-Za-z_0-9])" + re.escape(stem) + r"(?:\.cpp)?(?![A-Za-z_0-9])")
        for name in documents:
            for number, line in enumerate(Path(documents[name]["path"]).read_text().splitlines(), 1):
                if pattern.search(line):
                    mentions.append({"document": name, "line": number, "excerpt": line[:1000],
                        "scope": "Research mention only; a suggested source is not proof it was adopted."})
        nv = []
        # Same-stem branch files are immediate candidates, never independent sources.
        for path, raw in nv_codes:
            if Path(path).stem == stem:
                nv.append({"path": path, "commit": nv_pin, "sha256": sha(raw),
                    "url": f"{REPO}/blob/{nv_pin}/{quote(path)}", "comparison": compare(current, raw.decode()),
                    "scope": "AI-written normalize branch; immediate lineage candidate, not independent verification."})
        supplemental = None
        if stem == "Segment_Tree_Lazy_Persistent":
            for number, line in enumerate((ROOT / "archive/README.md").read_text().splitlines(), 1):
                if line.startswith("| Segment_Tree_Lazy_Persistent | own + fixes |"):
                    supplemental = {"document": "archive/README.md", "line": number, "quote": line,
                        "adoption_commit": git("rev-parse", "8842a35").strip(),
                        "scope": "Owner-code adaptation. Candidate archived as unverified was subsequently adopted in 8842a35; not a verified external implementation."}
        if stem == "XOR_Basis_Range":
            for number, line in enumerate(Path(documents["template_plan.md"]["path"]).read_text().splitlines(), 1):
                if line.startswith("- **Replaced and verified (17):**") and "XOR_Basis_Range" in line:
                    supplemental = {"document": "template_plan.md", "line": number, "quote": line,
                        "scope": "Recorded normalize import; same reusable token stream confirmed by the branch comparison. Normalize is not an independent trusted source."}
        records.append({"template": rel, "source_sha256": sha(current_bytes),
            "historical_attributions": claims.get(stem, []), "pinned_source_comparisons": related,
            "pre_restructure_revision": pre, "normalize_branch_candidates": nv,
            "coverage_source_notes": ledger.get(stem, []), "coverage_named_reference_comparisons": ledger_refs,
            "supplemental_local_source_note": supplemental,
            "research_mentions": mentions,
            "conclusion": "Historical source recovered; current changes still matter." if related else (
                "Research contains candidate sources or earlier lineage; no new external origin established." if mentions or pre or nv else
                "No additional source attribution recovered from these older resources.")})
    result = {"scope": "All active files; old attributions, not new correctness verdicts.",
        "documents": documents, "repositories": repos, "pre_restructure_commit": baseline,
        "normalize_branch_commit": nv_pin, "records": records,
        "counts": {"active_templates": len(records),
            "historical_external_attributions": sum(bool(r["historical_attributions"]) for r in records),
            "source_comparisons": sum(len(r["pinned_source_comparisons"]) for r in records),
            "pre_restructure_files": sum(bool(r["pre_restructure_revision"]) for r in records),
            "research_mentions": sum(bool(r["research_mentions"]) for r in records)}}
    result["counts"]["coverage_source_notes"] = sum(bool(r["coverage_source_notes"]) for r in records)
    result["counts"]["coverage_named_reference_comparisons"] = sum(len(r["coverage_named_reference_comparisons"]) for r in records)
    missing = [r["template"] for r in records if not r["coverage_source_notes"] and not r["historical_attributions"]
               and not r["supplemental_local_source_note"]
               and not active[Path(r["template"]).stem]["documented_lineage"]
               and not active[Path(r["template"]).stem]["review"]]
    result["remaining_without_standalone_source_record"] = missing
    result["counts"]["supplemental_local_source_notes"] = sum(bool(r["supplemental_local_source_note"]) for r in records)
    (OUT / "legacy.json").write_text(json.dumps(result, indent=2) + "\n")
    lines = ["# Recovered sources from the older research", "",
        "This extends the first audit using the exact four repository revisions named in the November research,",
        "frozen other/ files, the pre-restructure commit and the normalize branch. Template code is unchanged.", "",
        "Saved CP-Template memory was also read. It supplies scope/preferences, not extra per-file verification.",
        "Display diffs trim trailing whitespace; linked Git revisions and raw-file hashes preserve the exact originals.", "",
        "## Expansion source ledger recovered", "",
        "The briefs/coverage_notes_*.md files explicitly recorded sources outside the template headers.",
        "These were omitted from the first audit. The table preserves whether the note names code, an idea,",
        "a rewrite or only standard theory. A source note is not an independent accepted verdict.", "",
        "| Template | Recorded source used | Type of attribution | Original note | Named reference comparisons |",
        "|---|---|---|---|---|"]
    for r in records:
        for entry in r["coverage_source_notes"]:
            refs = "; ".join(f'[{ref["library"]}: {ref["path"]}]({ref["url"]})' for ref in r["coverage_named_reference_comparisons"]) or "No exact filename resolved"
            doc = documents[entry["document"]]
            source = entry["source_used"].replace("|", "&#124;")
            lines.append(f'| [{Path(r["template"]).stem}](../../{r["template"]}) | {source} | {entry["kind"]} | [{entry["document"]}:{entry["line"]}]({doc["path"]}:{entry["line"]}) | {refs} |')
    lines += ["",
        "## Remaining without a standalone source record", "",
        "These do not gain an exact external-origin claim from this recovery. This is a documentation gap,",
        "not a failed test and not a request to replace the implementation.", ""]
    for path in missing:
        lines.append(f"- [{Path(path).stem}](../../{path})")
    lines += ["",
        "The old reports themselves say their comparisons were read-only and untested. An attribution or code match",
        "is evidence of lineage, not a fresh judge verdict. A proposed replacement in coverage.md is not an adopted source.", "",
        "## Concrete comparison findings", "",
        "- DSU_Rollback: the pinned abowahbaz reference compresses paths in find(), but rollback logs only joins.",
        "  The current template uses a non-compressing loop. The [four-node reproducer](repros/rollback_reference.cpp)",
        "  prints the expected `1 0` with current code and `0 1` with the pinned reference;",
        "  [exact hashes and outputs](repros/rollback_result.json) are recorded. Restoring the old find() would introduce a bug.",
        "- Segment_Tree_Lazy: Mazen's range-add/range-sum structure is retained. Current build accepts const vector<ll>",
        "  and updates accept ll; node sums/tags remain ll. This is a typed adaptation, not a new ACL replacement.",
        "- CRT: the historical abowahbaz source uses mods[i] for both coefficients in the merge.",
        "  Current crt_pair instead uses both running and incoming moduli, handles inconsistent systems and uses",
        "  __int128 intermediates. Historical attribution must not be mistaken for unchanged upstream verification.",
        "- Gaussian_Elimination: the archive identifies a normalize replacement combining real Gauss and XOR Gauss.",
        "  Its old abowahbaz attribution concerns the predecessor, not every method of the current replacement.",
        "  Similarly, low textual overlap for MO, Tree_Isomorphism or Bits does not invalidate their historical origins.",
        "", "## Recovered historical attributions", "",
        "## Recovered historical attributions", "",
        "Each linked source is pinned. Token runs are mechanical comparisons, not a correctness score.",
        "The older match concerns the pre-restructure file, while the current match reflects subsequent fixes/rewrites.", "",
        "| Template | Historical attribution | Exact reference | Longest shared token run: old / current |",
        "|---|---|---|---|"]
    for r in records:
        stem = Path(r["template"]).stem
        for ref in r["pinned_source_comparisons"]:
            old_run = ref.get("pre_restructure_comparison", {}).get("longest_identical_run", "n/a")
            new_run = ref["current_comparison"]["longest_identical_run"]
            lines.append(f'| [{stem}](../../{r["template"]}) | {ref["author"]} | [{ref["path"]}]({ref["url"]}) | {old_run} / {new_run} |')
    lines += ["", "## Every current template", "",
        "'Mentioned' means the old research discusses it; it does not establish an external origin.", "",
        "| Template | Recovered attribution | Older research | Current changes since pre-restructure |",
        "|---|---|---|---|"]
    for r in records:
        stem = Path(r["template"]).stem
        authors = ", ".join(sorted({x["author"] for x in r["historical_attributions"]})) or ("See expansion source ledger" if r["coverage_source_notes"] else (
            "Local source note recovered (not independent upstream)" if r["supplemental_local_source_note"] else "Not established"))
        notes = "; ".join(f'[{x["document"]}:{x["line"]}]({documents[x["document"]]["path"]}:{x["line"]})'
            for x in r["research_mentions"][:2]) or "No mention found"
        pre = r["pre_restructure_revision"]
        change = (f'[View diff](../../{pre["diff"]})' if pre.get("diff") else "Same token stream") if pre else "Added later / no continuous history recovered"
        lines.append(f'| [{stem}](../../{r["template"]}) | {authors} | {notes} | {change} |')
    (OUT / "LEGACY.md").write_text("\n".join(lines) + "\n")
    print(json.dumps(result["counts"], indent=2))


if __name__ == "__main__":
    main()
