#!/usr/bin/env python3
"""Build the printable team notebook (PDF) from the templates.

usage: python3 tools/print.py [-o notebook.pdf] [--examples] [--team "Team name"]
  A4 landscape, two columns, 6.5pt Courier. A cover/contents section first, then every template
  in folder order. Header comments print in grey so the code stands out; the repeated
  `#include <bits/stdc++.h>` / `using namespace std;` lines are left out (every file assumes them).
  Each template title carries its README status (verified / unverified) and a 6-character hash of
  the full file (whitespace ignored), so a hand-typed copy can be checked:
      python3 tools/print.py --hash path/to/typed.cpp
  --examples  also print examples/ after the templates.
Needs only python3 and ghostscript (ps2pdf).
"""
import hashlib
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PAGE_W, PAGE_H = 842, 595  # A4 landscape, points
MARGIN, GAP, HEAD, FOOT = 20, 16, 18, 10
FONT, LEAD = 6.5, 7.25
COL_W = (PAGE_W - 2 * MARGIN - GAP) / 2
CHARS = int(COL_W / (FONT * 0.6))
LINES = int((PAGE_H - 2 * MARGIN - HEAD - FOOT) / LEAD)

NAVY = "0.10 0.22 0.42"
TITLE_BG = "0.87 0.91 0.97"
GREY = "0.40 0.40 0.40"
OK_GREEN = "0.10 0.50 0.20"
WARN = "0.75 0.40 0.00"
SKIP = {"#include <bits/stdc++.h>", "using namespace std;"}


def code_hash(text):
    return hashlib.md5(re.sub(r"\s+", "", text).encode()).hexdigest()[:6]


def readme_status():
    """name -> 'ok' / 'new' from the README index marks."""
    st = {}
    readme = ROOT / "README.md"
    if readme.exists():
        for name, mark in re.findall(r"\[([^\]]+)\]\([^)]+\.cpp\)( [✓⚠])?", readme.read_text()):
            st[name] = "ok" if "✓" in mark else ("new" if "⚠" in mark else "")
    return st


def sources(with_examples):
    files = []
    for d in sorted(ROOT.glob("[0-9][0-9]_*")):
        files += [(d.name, f) for f in sorted(d.glob("*.cpp"))]
    if with_examples:
        for d in sorted((ROOT / "examples").glob("[0-9][0-9]_*")):
            files += [("examples/" + d.name, f) for f in sorted(d.glob("*.cpp"))]
    return files


def pretty(sec):
    s = sec.split("/")[-1]
    return re.sub(r"^\d\d_", "", s).replace("_", " ")


def wrap(line):
    line = line.expandtabs(4).encode("ascii", "replace").decode()
    if not line:
        return [""]
    out = []
    while len(line) > CHARS:
        out.append(line[:CHARS])
        line = "    " + line[CHARS:]
    out.append(line)
    return out


def body_lines(text):
    """-> [(kind, line)]: 'cmt' for // header/comment lines, 'code' otherwise; blank runs collapsed."""
    out, blank = [], False
    for raw in text.rstrip().splitlines():
        if raw.strip() in SKIP:
            continue
        if not raw.strip():
            if blank or not out:
                continue
            blank = True
        else:
            blank = False
        kind = "cmt" if raw.lstrip().startswith("//") else "code"
        out += [(kind, w) for w in wrap(raw)]
    while out and not out[-1][1].strip():
        out.pop()
    return out


def layout(files, status):
    """-> pages (list of [col0, col1, section]); col = list of (kind, payload). Also toc entries."""
    pages, toc = [[[], [], None]], []
    col = 0

    def room():
        return LINES - len(pages[-1][col])

    def newcol():
        nonlocal col
        if col == 0:
            col = 1
        else:
            pages.append([[], [], None])
            col = 0

    section = None
    for sec, f in files:
        text = f.read_text()
        body = body_lines(text)
        if sec != section:
            section = sec
            if pages[-1][0] or pages[-1][1]:  # every section starts on a fresh page
                pages.append([[], [], None])
                col = 0
            pages[-1][col].append(("sec", pretty(sec)))
        if pages[-1][2] is None:
            pages[-1][2] = pretty(sec)
        if room() < min(len(body) + 2, 14):  # keep a title with at least 12 lines of its code
            newcol()
            if pages[-1][2] is None:
                pages[-1][2] = pretty(sec)
        h = code_hash(text)
        toc.append((sec, f.stem, h, len(pages), status.get(f.stem, "")))
        pages[-1][col].append(("title", (f.stem, h, status.get(f.stem, ""))))
        for kind, b in body:
            if room() <= 0:
                newcol()
                if pages[-1][2] is None:
                    pages[-1][2] = pretty(sec)
            pages[-1][col].append((kind, b))
        if room() > 1:
            pages[-1][col].append(("code", ""))
    return pages, toc


def ps_str(s):
    return "(" + s.replace("\\", "\\\\").replace("(", "\\(").replace(")", "\\)") + ")"


def toc_pages(toc, offset, team):
    rows, sec = [], None
    for s, name, h, page, st in toc:
        if s != sec:
            sec = s
            rows.append(("sec", pretty(s)))
        mark = {"ok": "+", "new": "!"}.get(st, " ")
        num = str(page + offset)
        dots = "." * max(2, CHARS - len(name) - len(num) - 13)
        rows.append(("toc", (f"{mark} {name} ", dots, f" {h}  {num}", st)))
    intro = [("cover", team), ("cmt", ""),
             ("cmt", "+ verified (brute-force test / judge AC)    ! new, compiled + smoke-checked only"),
             ("cmt", "Every file assumes #include <bits/stdc++.h> and using namespace std; and"),
             ("cmt", "compiles after #define int long long. Hash = md5 of the file, spaces ignored."),
             ("code", "")]
    rows = intro + rows
    pages = []
    for i in range(0, len(rows), 2 * LINES):
        chunk = rows[i:i + 2 * LINES]
        pages.append([chunk[:LINES], chunk[LINES:], "Contents"])
    return pages


def render(pages, path, team):
    ps = ["%!PS-Adobe-3.0", f"%%BoundingBox: 0 0 {PAGE_W} {PAGE_H}", "%%EndComments",
          f"<< /PageSize [{PAGE_W} {PAGE_H}] >> setpagedevice",
          f"/C /Courier findfont {FONT} scalefont def",
          f"/CO /Courier-Oblique findfont {FONT} scalefont def",
          f"/CB /Courier-Bold findfont {FONT + 1} scalefont def",
          "/H /Helvetica-Bold findfont 8.5 scalefont def /HR /Helvetica findfont 7 scalefont def",
          "/HS /Helvetica-Bold findfont 7 scalefont def /HC /Helvetica-Bold findfont 16 scalefont def",
          "/rshow { dup stringwidth pop neg 0 rmoveto show } def"]
    total = len(pages)
    top = PAGE_H - MARGIN
    for n, (cols0, cols1, section) in enumerate(pages, 1):
        ps.append(f"%%Page: {n} {n}")
        # running header
        ps.append(f"{NAVY} setrgbcolor H setfont {MARGIN} {top - 9} moveto {ps_str(team)} show")
        ps.append(f"{PAGE_W / 2} {top - 9} moveto {ps_str(section or '')} dup stringwidth pop 2 div "
                  f"neg 0 rmoveto show")
        ps.append(f"{PAGE_W - MARGIN} {top - 9} moveto {ps_str(f'{n} / {total}')} rshow")
        ps.append(f"1 setlinewidth {MARGIN} {top - 13} moveto {PAGE_W - 2 * MARGIN} 0 rlineto stroke")
        ps.append(f"0.8 setgray 0.4 setlinewidth {MARGIN + COL_W + GAP / 2} {MARGIN + FOOT} moveto "
                  f"0 {PAGE_H - 2 * MARGIN - HEAD - FOOT} rlineto stroke 0 setgray")
        for ci, col in enumerate((cols0, cols1)):
            x = MARGIN + ci * (COL_W + GAP)
            y = top - HEAD - LEAD
            for kind, item in col:
                if kind == "cover":
                    ps.append(f"{NAVY} setrgbcolor HC setfont {x} {y - 6} moveto "
                              f"{ps_str(item + '  -  Team Notebook')} show 0 setgray")
                    y -= LEAD
                elif kind == "sec":
                    ps.append(f"{NAVY} setrgbcolor {x - 2} {y - 2} {COL_W + 4} {LEAD + 1.2} rectfill")
                    ps.append(f"1 setgray HS setfont {x + 2} {y} moveto {ps_str(item.upper())} show 0 setgray")
                elif kind == "title":
                    name, h, st = item
                    ps.append(f"{TITLE_BG} setrgbcolor {x - 2} {y - 2} {COL_W + 4} {LEAD + 1.5} rectfill")
                    ps.append(f"{NAVY} setrgbcolor CB setfont {x} {y} moveto {ps_str(name)} show")
                    tag = {"ok": "verified", "new": "unverified"}.get(st, "")
                    color = OK_GREEN if st == "ok" else WARN
                    ps.append(f"{color} setrgbcolor HR setfont {x + COL_W - 40} {y} moveto "
                              f"{ps_str(tag)} rshow")
                    ps.append(f"{GREY} setrgbcolor C setfont {x + COL_W} {y} moveto {ps_str(h)} rshow 0 setgray")
                elif kind == "toc":
                    left, dots, right, st = item
                    ps.append(f"0 setgray C setfont {x} {y} moveto {ps_str(left)} show")
                    ps.append(f"0.6 setgray {ps_str(dots)} show 0 setgray {ps_str(right)} show")
                elif kind == "cmt":
                    ps.append(f"{GREY} setrgbcolor CO setfont {x} {y} moveto {ps_str(item)} show 0 setgray")
                else:
                    ps.append(f"0 setgray C setfont {x} {y} moveto {ps_str(item)} show")
                y -= LEAD
        ps.append("showpage")
    ps.append("%%EOF")
    with tempfile.NamedTemporaryFile("w", suffix=".ps", delete=False) as t:
        t.write("\n".join(ps))
    subprocess.run(["ps2pdf", "-dAutoRotatePages=/None", t.name, str(path)], check=True)
    Path(t.name).unlink()


def main():
    args = sys.argv[1:]
    if "--hash" in args:
        for p in args[args.index("--hash") + 1:]:
            print(code_hash(Path(p).read_text()), p)
        return
    out = Path(args[args.index("-o") + 1]) if "-o" in args else ROOT / "notebook.pdf"
    team = args[args.index("--team") + 1] if "--team" in args else "CP-Template"
    body, toc = layout(sources("--examples" in args), readme_status())
    front = toc_pages(toc, 1, team)
    front_n = len(front)
    front = toc_pages(toc, front_n + 1, team)  # page numbers shifted past the contents pages
    pages = front + body
    render(pages, out, team)
    print(f"{out}: {len(pages)} pages ({front_n} contents), {len(toc)} files")


if __name__ == "__main__":
    main()
