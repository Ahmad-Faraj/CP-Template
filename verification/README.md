# Verification records

The [source audit](provenance/README.md) lists all 282 templates, recoverable Git origins,
archived lineage claims and 18 manual upstream comparisons. It separates actual recorded origins
from independent reference comparisons. It does not upgrade test badges or establish a verified
external source for every file. Reviewed source/reference hashes are pinned in
`provenance/reviews.json`; regenerate the inventory with `python3 -B tools/audit_provenance.py`.
The named reference checkouts must exist at their recorded revisions.

The [older-resource follow-up](provenance/LEGACY.md) extends that audit with the four exact
teammate/coach repository revisions named in the November research. It recovers 40 historical
source attributions, records 42 source-file comparisons and links differences against 107
pre-restructure files. These are lineage records, not new correctness verdicts. Rebuild them
with `python3 -B tools/recover_legacy_sources.py` before regenerating the main source audit.
The [rollback DSU reproducer](provenance/repros/rollback_reference.cpp) documents a concrete
difference: the pinned upstream reference compresses paths without logging those changes;
the current template already avoids that problem. No template replacement was made.

Correction to the initial audit: `briefs/coverage_notes_*.md` outside this repository already
recorded the sources used for 142 active expansion templates. Those notes are now imported with
their qualifications intact: named implementation, idea/rewrite, or standard algorithm/formulas.
The follow-up resolves and compares 97 named reference files from those notes; that is mechanical
source comparison, not 97 new manual correctness reviews or judge verdicts.

The December 2026 sweep selected all 170 active templates that lacked a strong badge at its start.
Each has a source-hashed record here, a selected independent harness, optimized and ASan/UBSan runs,
and C++17 compile checks with and without `#define int long long`. Sweep harnesses already use that
macro; dedicated harnesses receive an additional runtime check with it. Leak detection is disabled
for contest-lifetime allocations. Tests run with the ordinary process stack, not an unlimited stack.

- `summary.json`: checked totals, current hashes, outstanding failures and evidence counts.
- `findings.json`: template defects, stack limitations and harness defects fixed during this sweep.
- `<Template>.json` and `logs/`: commands, exit codes and test output. Empty build output is omitted.
- `adapters/`, `official/`: official Library Checker problems, adapter/source hashes and per-case results.
- `online/`: new online verdict links, exact source hashes and the operations exercised.
- `inventory.json`: all active templates, selected harness candidates and stale test includes.

Run from the repository root:

```sh
python3 -B tools/verify_remaining.py --run
python3 -B tools/verify_intll.py
python3 -B tools/verify_official.py
python3 -B tools/verification_summary.py
```

An explicit `--filter Stem` on the first or third command rechecks a particular template.
Official-data checks use the saved datasets in the adjacent
`acpc-2026-research/refs/library-checker-problems` checkout. The Python tools require Python 3.11+.
Temporary executable paths in old command records are historical; rerunning the scripts rebuilds them.

Passing a harness means its assertions passed. A judge adapter exercises the operations it uses,
not every public method. Read the scope and assumptions before reusing a template. Known timeouts
are retained as timing limitations and are not relabeled as wrong answers or online acceptances.
