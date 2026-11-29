#!/usr/bin/env python3
"""Build the printable team notebook (PDF) from the templates.

usage: python3 tools/print.py [-o notebook.pdf] [--examples]
  A4 landscape, two columns, 6.5pt Courier. Contents page first, then every template in folder
  order. Each template title carries a 6-character hash of its code (whitespace ignored) so a
  hand-typed copy can be checked: python3 tools/print.py --hash path/to/typed.cpp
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
MARGIN, GAP, HEAD = 22, 18, 16
FONT, LEAD = 6.5, 7.2
COL_W = (PAGE_W - 2 * MARGIN - GAP) / 2
CHARS = int(COL_W / (FONT * 0.6))
LINES = int((PAGE_H - 2 * MARGIN - HEAD) / LEAD)


def code_hash(text):
    return hashlib.md5(re.sub(r"\s+", "", text).encode()).hexdigest()[:6]


def sources(with_examples):
    files = []
    for d in sorted(ROOT.glob("[0-9][0-9]_*")):
        files += [(d.name, f) for f in sorted(d.glob("*.cpp"))]
    if with_examples:
        for d in sorted((ROOT / "examples").glob("[0-9][0-9]_*")):
            files += [("examples/" + d.name, f) for f in sorted(d.glob("*.cpp"))]
    return files


def wrap(line):
    line = line.expandtabs(4).encode("ascii", "replace").decode()
    if not line:
        return [""]
    out = []
    while len(line) > CHARS:
        out.append(line[:CHARS])
        line = "  " + line[CHARS:]
    out.append(line)
    return out


def layout(files):
    """-> list of pages; page = [col0, col1]; col = list of (kind, text). Also toc entries."""
    pages, toc = [[[], []]], []
    col = 0

    def room():
        return LINES - len(pages[-1][col])

    def newcol():
        nonlocal col
        if col == 0:
            col = 1
        else:
            pages.append([[], []])
            col = 0

    section = None
    for sec, f in files:
        text = f.read_text()
        body = [w for line in text.rstrip().splitlines() for w in wrap(line)]
        if sec != section:
            section = sec
            if room() < 8:
                newcol()
            pages[-1][col].append(("sec", sec.replace("_", " ")))
        if room() < min(len(body) + 2, 12):  # keep a title with at least 10 lines of its code
            newcol()
        title = f"{f.stem}  [{code_hash(text)}]"
        toc.append((sec, f.stem, code_hash(text), len(pages)))
        pages[-1][col].append(("title", title))
        for b in body:
            if room() <= 0:
                newcol()
            pages[-1][col].append(("code", b))
        if room() > 0:
            pages[-1][col].append(("code", ""))
    return pages, toc


def ps_str(s):
    return "(" + s.replace("\\", "\\\\").replace("(", "\\(").replace(")", "\\)") + ")"


def toc_pages(toc, offset):
    rows, sec = [], None
    for s, name, h, page in toc:
        if s != sec:
            sec = s
            rows.append(("sec", s.replace("_", " ")))
        dots = "." * max(2, CHARS - len(name) - len(str(page + offset)) - 10)
        rows.append(("code", f"{name} {dots} {h}  {page + offset}"))
    pages = []
    for i in range(0, len(rows), 2 * LINES):
        chunk = rows[i:i + 2 * LINES]
        pages.append([chunk[:LINES], chunk[LINES:]])
    return pages


def render(pages, path):
    ps = ["%!PS-Adobe-3.0", f"%%BoundingBox: 0 0 {PAGE_W} {PAGE_H}", "%%EndComments",
          f"<< /PageSize [{PAGE_W} {PAGE_H}] >> setpagedevice",
          "/C /Courier findfont 6.5 scalefont def /CB /Courier-Bold findfont 7.5 scalefont def",
          "/H /Helvetica-Bold findfont 9 scalefont def"]
    total = len(pages)
    for n, (head, cols) in enumerate(pages, 1):
        ps.append(f"%%Page: {n} {n}")
        ps.append(f"H setfont {MARGIN} {PAGE_H - MARGIN - 8} moveto {ps_str(head)} show")
        right = f"{n} / {total}"
        ps.append(f"{PAGE_W - MARGIN - 5 * len(right)} {PAGE_H - MARGIN - 8} moveto {ps_str(right)} show")
        ps.append(f"0.5 setlinewidth {MARGIN + COL_W + GAP / 2} {MARGIN} moveto "
                  f"0 {PAGE_H - 2 * MARGIN - HEAD} rlineto stroke")
        for ci, col in enumerate(cols):
            x = MARGIN + ci * (COL_W + GAP)
            y = PAGE_H - MARGIN - HEAD - LEAD
            for kind, text in col:
                if kind == "sec":
                    ps.append(f"0.85 setgray {x - 2} {y - 2} {COL_W + 4} {LEAD + 1} rectfill 0 setgray")
                    ps.append(f"CB setfont {x} {y} moveto {ps_str(text.upper())} show")
                elif kind == "title":
                    ps.append(f"CB setfont {x} {y} moveto {ps_str(text)} show")
                    ps.append(f"0.3 setlinewidth {x} {y - 1.5} moveto {COL_W} 0 rlineto stroke")
                else:
                    ps.append(f"C setfont {x} {y} moveto {ps_str(text)} show")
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
    body, toc = layout(sources("--examples" in args))
    front = toc_pages(toc, 1)
    front_n = len(front)
    front = toc_pages(toc, front_n + 1)  # page numbers shifted past the contents pages
    pages = [("CP-Template - contents", c) for c in front]
    pages += [("CP-Template", c) for c in body]
    render(pages, out)
    print(f"{out}: {len(pages)} pages ({front_n} contents), {len(toc)} files")


if __name__ == "__main__":
    main()
