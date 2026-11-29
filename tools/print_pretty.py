#!/usr/bin/env python3
"""Build the colour team notebook (PDF): syntax-highlighted code in rounded boxes, numbered sections,
clickable contents and PDF bookmarks.

usage: uv run --with reportlab --with pygments python tools/print_pretty.py \
           [-o notebook.pdf] [--team "Team name"] [--examples]
  A4 landscape, two columns, DejaVu Sans Mono 7pt. The repeated `#include <bits/stdc++.h>` /
  `using namespace std;` lines are left out (every file assumes them). Each title shows its README
  status (verified / new) and the 6-character hash used by `tools/print.py --hash`.
"""
import hashlib
import re
import sys
from pathlib import Path

from pygments.lexers import CppLexer
from pygments.token import Comment, Keyword, Name, Number, Operator, Punctuation, String
from reportlab.lib.colors import Color
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.pdfgen import canvas

ROOT = Path(__file__).resolve().parent.parent
FONT_DIR = Path("/usr/share/fonts/truetype/dejavu")
for name, file in [("Mono", "DejaVuSansMono.ttf"), ("MonoB", "DejaVuSansMono-Bold.ttf"),
                   ("MonoI", "DejaVuSansMono-Oblique.ttf"), ("Sans", "DejaVuSans.ttf"),
                   ("SansB", "DejaVuSans-Bold.ttf")]:
    pdfmetrics.registerFont(TTFont(name, str(FONT_DIR / file)))

W, H = 842, 595                      # A4 landscape
M, GAP, HEAD, FOOT = 26, 18, 20, 16  # margins, column gap, header/footer bands
COL_W = (W - 2 * M - GAP) / 2
FS, LEAD = 7.0, 8.3                  # code font size / line height
GUT = 16                             # line-number gutter inside a box
PAD = 5
CW = pdfmetrics.stringWidth("M", "Mono", FS)
CHARS = int((COL_W - GUT - 2 * PAD) / CW)
TOP, BOT = H - M - HEAD, M + FOOT

BLUE = Color(0.05, 0.22, 0.62)
INK = Color(0.12, 0.12, 0.14)
GREYT = Color(0.45, 0.47, 0.5)
BOX_BG = Color(0.965, 0.97, 0.978)
BOX_LN = Color(0.80, 0.82, 0.86)
SHADOW = Color(0.86, 0.87, 0.89)
OK = Color(0.12, 0.55, 0.25)
NEW = Color(0.85, 0.45, 0.05)
SKIP = {"#include <bits/stdc++.h>", "using namespace std;"}

STYLE = [  # (token type, colour, font) — first match wins
    (Comment.Preproc, Color(0.60, 0.33, 0.00), "Mono"),
    (Comment, Color(0.42, 0.47, 0.50), "MonoI"),
    (Keyword.Type, Color(0.00, 0.45, 0.50), "MonoB"),
    (Keyword, Color(0.05, 0.25, 0.75), "MonoB"),
    (Name.Function, Color(0.62, 0.36, 0.05), "Mono"),
    (Name.Class, Color(0.00, 0.45, 0.50), "MonoB"),
    (String, Color(0.75, 0.15, 0.10), "Mono"),
    (Number, Color(0.10, 0.50, 0.15), "Mono"),
    (Operator, Color(0.45, 0.12, 0.55), "Mono"),
]
BRACKET = Color(0.55, 0.12, 0.55)


def code_hash(text):
    return hashlib.md5(re.sub(r"\s+", "", text).encode()).hexdigest()[:6]


def readme_status():
    st = {}
    readme = ROOT / "README.md"
    if readme.exists():
        for name, mark in re.findall(r"\[([^\]]+)\]\([^)]+\.cpp\)( [✓⚠])?", readme.read_text()):
            st[name] = "ok" if "✓" in mark else ("new" if "⚠" in mark else "")
    return st


def pretty(sec):
    return re.sub(r"^\d\d_", "", sec.split("/")[-1]).replace("_", " ")


def style_of(tt, text):
    for t, col, font in STYLE:
        if tt in t:
            return col, font
    if tt in Punctuation and text.strip() and set(text.strip()) <= set("()[]{}"):
        return BRACKET, "Mono"
    return INK, "Mono"


def code_lines(text):
    """-> list of visual lines; each = (number or None, [(text, colour, font)])."""
    kept, blank = [], False
    for raw in text.rstrip().splitlines():
        if raw.strip() in SKIP:
            continue
        if not raw.strip():
            if blank or not kept:
                continue
            blank = True
        else:
            blank = False
        kept.append(raw.expandtabs(4).rstrip())
    src = "\n".join(kept) + "\n"
    logical, cur = [], []
    for tt, val in CppLexer(stripnl=False, ensurenl=True).get_tokens(src):
        parts = val.split("\n")
        for i, p in enumerate(parts):
            if i:
                logical.append(cur)
                cur = []
            if p:
                cur.append((p, *style_of(tt, p)))
    if cur:
        logical.append(cur)
    out = []
    for n, toks in enumerate(logical[:len(kept)], 1):
        chars = [(ch, col, font) for text_, col, font in toks for ch in text_]
        indent = len(kept[n - 1]) - len(kept[n - 1].lstrip()) + 4
        first = True
        while chars:
            limit = CHARS if first else CHARS - indent
            if len(chars) <= limit:
                cut = len(chars)
            else:
                spaces = [i for i in range(limit, int(limit * 0.55), -1) if chars[i][0] == " "]
                cut = spaces[0] if spaces else limit
            piece, chars = chars[:cut], chars[cut:]
            while chars and chars[0][0] == " ":
                chars = chars[1:]
            line = [] if first else [(" " * indent, INK, "Mono")]
            for ch, col, font in piece:  # regroup runs of the same style
                if line and line[-1][1] is col and line[-1][2] == font:
                    line[-1] = (line[-1][0] + ch, col, font)
                else:
                    line.append((ch, col, font))
            out.append((n if first else None, line))
            first = False
    return out


def sources(with_examples):
    files = []
    for d in sorted(ROOT.glob("[0-9][0-9]_*")):
        files += [(d.name, f) for f in sorted(d.glob("*.cpp"))]
    if with_examples:
        for d in sorted((ROOT / "examples").glob("[0-9][0-9]_*")):
            files += [("examples/" + d.name, f) for f in sorted(d.glob("*.cpp"))]
    return files


def layout(files, status):
    """-> pages: list of dict(section=str, items=[...]); toc rows."""
    pages, toc = [], []
    page = col = y = None

    def new_page(section):
        nonlocal page, col, y
        page = {"section": section, "items": []}
        pages.append(page)
        col, y = 0, TOP

    def next_col():
        nonlocal col, y
        if col == 0:
            col, y = 1, TOP
        else:
            new_page(page["section"])

    sec_no, sub_no, section = 0, 0, None
    for sec, f in files:
        if sec != section:
            section, sec_no, sub_no = sec, sec_no + 1, 0
            new_page(pretty(sec))
            page["items"].append(("section", col, y, f"{sec_no}", pretty(sec)))
            toc.append(("section", f"{sec_no}", pretty(sec), len(pages) - 1, f"s{sec_no}", ""))
            y -= 26
        sub_no += 1
        text = f.read_text()
        lines = code_lines(text)
        if y - 16 - min(len(lines), 10) * LEAD - 2 * PAD < BOT:
            next_col()
        key = f"t{sec_no}_{sub_no}"
        num = f"{sec_no}.{sub_no}"
        page["items"].append(("title", col, y, num, f.stem, status.get(f.stem, ""),
                              code_hash(text), key))
        toc.append(("title", num, f.stem, len(pages) - 1, key, status.get(f.stem, "")))
        y -= 15
        i = 0
        while i < len(lines):
            room = int((y - BOT - 2 * PAD) / LEAD)
            if room < 3:
                next_col()
                continue
            chunk = lines[i:i + room]
            page["items"].append(("box", col, y, chunk, i > 0, i + room < len(lines)))
            y -= len(chunk) * LEAD + 2 * PAD + 9
            i += room
    return pages, toc


def draw_header(c, n, total, section, team):
    c.setFillColor(GREYT)
    c.setFont("Sans", 7.5)
    c.drawString(M, H - M - 9, f"{team}  ·  Team Notebook")
    c.setFillColor(BLUE)
    c.setFont("SansB", 8.5)
    c.drawRightString(W - M, H - M - 9, section)
    c.setStrokeColor(BOX_LN)
    c.setLineWidth(0.6)
    c.line(M, H - M - 13, W - M, H - M - 13)
    c.line(M, M + 10, W - M, M + 10)
    c.setFillColor(GREYT)
    c.setFont("Sans", 7.5)
    c.drawCentredString(W / 2, M + 1, f"{n}")


def draw_page(c, page, team, n, total):
    draw_header(c, n, total, page["section"], team)
    for it in page["items"]:
        kind, col, y = it[0], it[1], it[2]
        x = M + col * (COL_W + GAP)
        if kind == "section":
            _, _, _, num, name = it
            c.bookmarkPage(f"s{num}")
            c.addOutlineEntry(f"{num}  {name}", f"s{num}", level=0)
            c.setFillColor(BLUE)
            c.setFont("SansB", 15)
            c.drawString(x, y - 14, f"{num}")
            c.drawString(x + 22, y - 14, name)
            c.setStrokeColor(BLUE)
            c.setLineWidth(1.2)
            c.line(x, y - 19, x + COL_W, y - 19)
        elif kind == "title":
            _, _, _, num, name, st, h, key = it
            c.bookmarkPage(key, fit="XYZ", top=y + 4)
            c.addOutlineEntry(f"{num}  {name}", key, level=1)
            c.setFillColor(BLUE)
            c.setFont("SansB", 9.5)
            c.drawString(x, y - 10, num)
            c.drawString(x + 28, y - 10, name.replace("_", " "))
            c.setFont("Mono", 6.5)
            c.setFillColor(GREYT)
            c.drawRightString(x + COL_W, y - 10, h)
            if st:
                label = "verified" if st == "ok" else "new"
                tw = pdfmetrics.stringWidth(label, "SansB", 6) + 8
                px = x + COL_W - 34 - tw
                c.setFillColor(OK if st == "ok" else NEW)
                c.roundRect(px, y - 12, tw, 9, 3, stroke=0, fill=1)
                c.setFillColor(Color(1, 1, 1))
                c.setFont("SansB", 6)
                c.drawCentredString(px + tw / 2, y - 9.5, label)
        else:
            _, _, _, chunk, cont_top, cont_bot = it
            hgt = len(chunk) * LEAD + 2 * PAD
            by = y - hgt
            c.setFillColor(SHADOW)
            c.roundRect(x + 1.5, by - 1.5, COL_W, hgt, 4, stroke=0, fill=1)
            c.setFillColor(BOX_BG)
            c.setStrokeColor(BOX_LN)
            c.setLineWidth(0.6)
            c.roundRect(x, by, COL_W, hgt, 4, stroke=1, fill=1)
            c.setStrokeColor(Color(0.88, 0.89, 0.92))
            c.line(x + GUT, by + 2, x + GUT, y - 2)
            ty = y - PAD - FS
            for num, toks in chunk:
                c.setFont("Mono", 5.8)
                c.setFillColor(GREYT)
                c.drawRightString(x + GUT - 3, ty + 0.5, str(num) if num else "↪")
                tx = x + GUT + PAD
                for text, colour, font in toks:
                    c.setFillColor(colour)
                    c.setFont(font, FS)
                    c.drawString(tx, ty, text)
                    tx += len(text) * CW
                ty -= LEAD
            if cont_bot:
                c.setFont("SansB", 6)
                c.setFillColor(GREYT)
                c.drawRightString(x + COL_W - 4, by + 2.5, "continued")


def toc_layout(toc, first_body_page):
    rows_per_col = int((TOP - BOT - 70) / 9.2)
    cols, pages = [], []
    for r in toc:
        if not cols or len(cols[-1]) >= rows_per_col:
            cols.append([])
        cols[-1].append(r)
    for i in range(0, len(cols), 3):
        pages.append(cols[i:i + 3])
    return pages


def draw_toc(c, pages, team, offset, total):
    cw = (W - 2 * M - 2 * GAP) / 3
    for pi, cols in enumerate(pages):
        draw_header(c, pi + 1, total, "Contents", team)
        y0 = TOP
        if pi == 0:
            c.setFillColor(BLUE)
            c.setFont("SansB", 22)
            c.drawString(M, TOP - 22, "Team Notebook")
            c.setFillColor(INK)
            c.setFont("Sans", 11)
            c.drawString(M, TOP - 38, team)
            c.setFillColor(GREYT)
            c.setFont("Sans", 7.5)
            c.drawString(M + 260, TOP - 22, "Every file assumes #include <bits/stdc++.h> and "
                         "using namespace std; and compiles after #define int long long.")
            c.drawString(M + 260, TOP - 32, "verified = brute-force test or judge AC.   new = "
                         "compiled and smoke-checked only.   Hash: tools/print.py --hash file.cpp")
        y0 = TOP - 60
        for ci, col in enumerate(cols):
            x = M + ci * (cw + GAP)
            y = y0
            for kind, num, name, page, key, st in col:
                pno = page + offset + 1
                if kind == "section":
                    y -= 3
                    c.setFillColor(BLUE)
                    c.roundRect(x - 2, y - 3, cw + 4, 10.5, 2, stroke=0, fill=1)
                    c.setFillColor(Color(1, 1, 1))
                    c.setFont("SansB", 8)
                    c.drawString(x + 2, y, f"{num}   {name}")
                    c.drawRightString(x + cw - 2, y, str(pno))
                    c.linkRect("", key, (x, y - 3, x + cw, y + 8), relative=0)
                    y -= 12
                else:
                    c.setFont("Sans", 7.2)
                    c.setFillColor(GREYT)
                    c.drawString(x, y, num)
                    c.setFillColor(INK)
                    label = name.replace("_", " ")
                    c.drawString(x + 22, y, label)
                    if st == "new":
                        c.setFillColor(NEW)
                        c.circle(x + 26 + pdfmetrics.stringWidth(label, "Sans", 7.2), y + 2.3, 1.3,
                                 stroke=0, fill=1)
                    c.setFillColor(INK)
                    c.drawRightString(x + cw, y, str(pno))
                    c.setStrokeColor(Color(0.85, 0.86, 0.88))
                    c.setDash(0.5, 1.5)
                    lx = x + 30 + pdfmetrics.stringWidth(label, "Sans", 7.2)
                    c.line(lx, y + 1, x + cw - 14, y + 1)
                    c.setDash()
                    c.linkRect("", key, (x, y - 2, x + cw, y + 7), relative=0)
                    y -= 9.2
        c.showPage()


def main():
    args = sys.argv[1:]
    out = Path(args[args.index("-o") + 1]) if "-o" in args else ROOT / "notebook.pdf"
    team = args[args.index("--team") + 1] if "--team" in args else "CP-Template"
    pages, toc = layout(sources("--examples" in args), readme_status())
    tpages = toc_layout(toc, 0)
    total = len(tpages) + len(pages)
    c = canvas.Canvas(str(out), pagesize=(W, H))
    c.setTitle(f"{team} - Team Notebook")
    c.showOutline()
    draw_toc(c, tpages, team, len(tpages), total)
    for i, p in enumerate(pages):
        draw_page(c, p, team, len(tpages) + i + 1, total)
        c.showPage()
    c.save()
    print(f"{out}: {total} pages ({len(tpages)} contents), {sum(1 for t in toc if t[0] == 'title')} files")


if __name__ == "__main__":
    main()
