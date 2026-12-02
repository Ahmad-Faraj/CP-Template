#!/usr/bin/env python3
"""Build the colour team notebook (PDF): syntax-highlighted code in rounded boxes, numbered sections,
clickable contents and PDF bookmarks.

usage: uv run --with reportlab --with pygments --with matplotlib python tools/print_pretty.py \
           [-o notebook.pdf] [--team "Team name"] [--examples]
  A4 landscape, two columns, DejaVu Sans Mono 7pt. $...$ in headers and notes is typeset maths. The repeated `#include <bits/stdc++.h>` /
  `using namespace std;` lines are left out (every file assumes them). Each title shows its README
  status (verified / tested) and the 6-character hash used by `tools/print.py --hash`.
  Inside each section the core templates (tools/core.txt, starred) come first, then an "Extras"
  sub-header and the rest.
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
TESTED = Color(0.10, 0.45, 0.70)
CARD_BG = Color(0.925, 0.945, 0.99)
CARD_LN = Color(0.70, 0.76, 0.92)
TRAP = Color(0.75, 0.12, 0.10)
CFS, CLEAD, CMFS = 7.6, 9.4, 6.9      # card: text size, line height, mono size
LABW = 50                            # card label column
LABELS = {"What", "Use when", "Usage", "Handles", "Not", "Time", "Indexing", "Note", "Memory", "Input",
          "Output", "Returns", "Example", "Limits"}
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


GOLD = Color(0.85, 0.60, 0.02)
SUB_BG = Color(0.88, 0.965, 0.98)    # "Extras" sub-header band: light cyan
SUB_INK = Color(0.0, 0.47, 0.56)
SUB_TXT = Color(0.20, 0.42, 0.48)
WHAT_C = Color(0.36, 0.40, 0.45)     # header label colours (text stays INK; Note text stays TRAP)
USAGE_C = Color(0.0, 0.45, 0.50)
TIME_C = Color(0.62, 0.36, 0.0)
IDX_C = Color(0.48, 0.18, 0.56)
LABEL_C = {"What": WHAT_C, "Use when": BLUE, "Usage": USAGE_C, "Example": USAGE_C,
           "Time": TIME_C, "Memory": TIME_C, "Indexing": IDX_C, "Note": TRAP,
           "Handles": WHAT_C, "Not": WHAT_C}


def core_set():
    """tools/core.txt: one stem per line ('# ...' comments allowed) -> starred templates."""
    f = ROOT / "tools" / "core.txt"
    if not f.exists():
        return set()
    return {ln.split("#")[0].strip() for ln in f.read_text().splitlines() if ln.split("#")[0].strip()}


CORE = set()


def readme_status():
    st = {}
    readme = ROOT / "README.md"
    if readme.exists():
        for name, mark in re.findall(r"\[([^\]]+)\]\([^)]+\.cpp\)( [✓⚠])?", readme.read_text()):
            st[name] = "ok" if "✓" in mark else ("new" if "⚠" in mark else "")
    return st


def pretty(sec):
    return re.sub(r"^\d\d_", "", sec.split("/")[-1]).replace("_", " ")  # 11_Notes -> Notes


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


# ---------- header card -------------------------------------------------------------------------
# A card line is (label, xoff, [(text, colour, font, size)]); label is drawn in the label column.

def wrap(text, font, size, width):
    words, lines, cur = text.split(" "), [], ""
    for w in words:
        t = (cur + " " + w) if cur else w
        if pdfmetrics.stringWidth(t, font, size) <= width or not cur:
            cur = t
        else:
            lines.append(cur)
            cur = w
    if cur:
        lines.append(cur)
    return lines or [""]


def wrap_mono(text, size, width):
    n = max(10, int(width / pdfmetrics.stringWidth("M", "Mono", size)))
    ind = len(text) - len(text.lstrip())
    out, first = [], True
    while text:
        lim = n if first else n - ind - 2
        if len(text) <= lim:
            out.append(text if first else " " * (ind + 2) + text)
            break
        cut = text.rfind(" ", int(lim * 0.5), lim)
        cut = cut if cut > 0 else lim
        out.append(text[:cut] if first else " " * (ind + 2) + text[:cut])
        text, first = text[cut:].lstrip(), False
    return out or [""]


def split_header(text):
    lines = text.splitlines()
    i = 0
    while i < len(lines) and lines[i].startswith("//"):
        i += 1
    return lines[:i], "\n".join(lines[i:])


EXTRA_KEEP = {"Use when", "Usage", "Note"}  # Extras cards show only these fields


def header_card(hlines, stem, extra=False):
    """Parse '// Label: text' blocks -> card lines. Usage keeps its line breaks in monospace."""
    fields = []
    for k, raw in enumerate(hlines):
        body = raw[2:]
        lm = re.match(r" ?([A-Z][A-Za-z ]{1,14}):", body)
        if k == 0 and not (lm and lm.group(1) in LABELS):
            body = re.sub(r"^\s*" + re.escape(stem.replace("_", " ")) + r"\s*:\s*", "", body,
                          flags=re.I)
            body = re.sub(r"^\s*" + re.escape(stem) + r"\s*:\s*", "", body, flags=re.I)
            fields.append(["", [body.strip()]])
            continue
        m = re.match(r" ?([A-Z][A-Za-z ]{1,14}):\s?(.*)$", body)
        if m and (m.group(1) in LABELS or not fields):
            label = m.group(1) if m.group(1) in LABELS else ""
            first = m.group(2) if label else body.strip()
            if not label and m.group(1).replace(" ", "_").lower() == stem.lower():
                first = m.group(2)  # "// Name: sentence" -> just the sentence
            fields.append([label, [first]])
        elif fields:
            fields[-1][1].append(body)
        else:
            fields.append(["", [body.strip()]])
    if extra:
        fields = [f for f in fields if f[0] in EXTRA_KEEP]
    width = COL_W - 2 * PAD - LABW
    out = []
    for label, parts in fields:
        if label in ("Usage", "Example"):
            base = min((len(p) - len(p.lstrip()) for p in parts[1:] if p.strip()), default=0)
            rows = [parts[0]] + [p[base:] for p in parts[1:]]
            first = True
            for r in rows:
                if not r.strip():
                    continue
                for w in wrap_mono(r.rstrip(), CMFS, width):
                    out.append((label if first else "", LABW, [(w, INK, "Mono", CMFS)]))
                    first = False
            continue
        bullets = []
        for part in parts:
            ps = part.strip()
            if ps.startswith(("- ", "* ", "• ")):
                bullets.append(ps[2:].strip())
            elif bullets and ps:
                bullets[-1] += " " + ps
        if label and bullets:
            col = TRAP if label == "Note" else INK
            first = True
            pre = [q for q in [parts[0].strip()] if q and not q.startswith(("- ", "* ", "• "))]
            for q in pre:
                for segs in rich_wrap(q, "Sans", CFS, col, width):
                    out.append((label if first else "", LABW, segs))
                    first = False
            bw = pdfmetrics.stringWidth("• ", "SansB", CFS)
            for b in bullets:
                for i, segs in enumerate(rich_wrap(b, "Sans", CFS, col, width - bw)):
                    if i == 0:
                        out.append((label if first else "", LABW, [("• ", BLUE, "SansB", CFS)] + segs))
                    else:
                        out.append(("", LABW + bw, segs))
                    first = False
            continue
        text = " ".join(p.strip() for p in parts if p.strip())
        if not label:
            for segs in rich_wrap(text, "SansB", CFS, INK, COL_W - 2 * PAD):
                out.append(("", 0, segs))
            continue
        col = TRAP if label == "Note" else INK
        for i, segs in enumerate(rich_wrap(text, "Sans", CFS, col, width)):
            out.append((label if i == 0 else "", LABW, segs))
    return out


# ---------- notes (markdown + LaTeX -> readable unicode) ----------------------------------------
SUP = dict(zip("0123456789+-=()nikx", "⁰¹²³⁴⁵⁶⁷⁸⁹⁺⁻⁼⁽⁾ⁿⁱᵏˣ"))
SUB = dict(zip("0123456789+-=()aeoxhklmnpstijruv", "₀₁₂₃₄₅₆₇₈₉₊₋₌₍₎ₐₑₒₓₕₖₗₘₙₚₛₜᵢⱼᵣᵤᵥ"))
SYM = {"le": "≤", "leq": "≤", "ge": "≥", "geq": "≥", "ne": "≠", "neq": "≠", "cdot": "·",
       "times": "×", "oplus": "⊕", "sum": "Σ", "prod": "Π", "infty": "∞", "approx": "≈",
       "equiv": "≡", "bmod": " mod ", "mod": " mod ", "mid": "|", "lfloor": "⌊", "rfloor": "⌋",
       "lceil": "⌈", "rceil": "⌉", "dots": "…", "ldots": "…", "cdots": "…", "to": "→", "in": "∈",
       "cap": "∩", "cup": "∪", "forall": "∀", "phi": "φ", "varphi": "φ", "pi": "π", "mu": "μ",
       "lambda": "λ", "sigma": "σ", "tau": "τ", "alpha": "α", "beta": "β", "gcd": "gcd",
       "log": "log", "ln": "ln", "max": "max", "min": "min", "tan": "tan", "quad": "  ",
       "qquad": "  ", "&": "&", "%": "%", "#": "#", "_": "_", "{": "{", "}": "}", "n": " "}
DROP = {"left", "right", "bigl", "bigr", "Bigl", "Bigr", "bf", "displaystyle", ",", ";", "!", ":",
        "begin", "end"}


def tex(s):
    out, i = [], 0

    def group(j):  # -> (converted content, next index)
        while j < len(s) and s[j] == " ":
            j += 1
        if j < len(s) and s[j] == "{":
            d, k = 0, j
            while k < len(s):
                d += {"{": 1, "}": -1}.get(s[k], 0)
                if d == 0:
                    break
                k += 1
            return tex(s[j + 1:k]), k + 1
        if j < len(s) and s[j] == "\\":
            m = re.match(r"\\([A-Za-z]+|.)", s[j:])
            return tex(m.group(0)), j + len(m.group(0))
        return (s[j], j + 1) if j < len(s) else ("", j)

    def paren(t):
        return t if re.fullmatch(r"[\w.]+|\(.*\)", t) else f"({t})"

    while i < len(s):
        ch = s[i]
        if ch == "\\":
            m = re.match(r"\\([A-Za-z]+|.)", s[i:])
            cmd, i = m.group(1), i + len(m.group(0))
            if cmd in ("frac", "dfrac", "tfrac"):
                a, i = group(i)
                b, i = group(i)
                out.append(f"{paren(a)}/{paren(b)}")
            elif cmd in ("binom", "dbinom"):
                a, i = group(i)
                b, i = group(i)
                out.append(f"C({a}, {b})")
            elif cmd == "sqrt":
                a, i = group(i)
                out.append(f"√{paren(a)}")
            elif cmd == "pmod":
                a, i = group(i)
                out.append(f" (mod {a})")
            elif cmd in ("text", "textrm", "mathrm", "operatorname", "mathbf", "boxed", "mathit"):
                a, i = group(i)
                out.append(a)
            elif cmd == "mathbb":
                a, i = group(i)
                out.append({"Z": "ℤ", "N": "ℕ", "R": "ℝ", "Q": "ℚ"}.get(a, a))
            elif cmd in SYM:
                out.append(SYM[cmd])
            elif cmd not in DROP:
                out.append(cmd)
        elif ch in "^_":
            a, i = group(i + 1)
            a = a.replace(" ", "")
            table = SUP if ch == "^" else SUB
            if a and all(c in table for c in a):
                out.append("".join(table[c] for c in a))
            else:
                out.append(ch + (a if len(a) == 1 else f"({a})"))
        elif ch in "{}":
            i += 1
        else:
            out.append(ch)
            i += 1
    return re.sub(r"  +", " ", "".join(out))


# ---------- $...$ maths: typeset with matplotlib mathtext (falls back to unicode if unavailable) ----
try:
    import matplotlib
    matplotlib.use("Agg")
    matplotlib.rcParams["mathtext.fontset"] = "dejavusans"
    from matplotlib.font_manager import FontProperties
    from matplotlib.mathtext import MathTextParser
    from PIL import Image
    from reportlab.lib.utils import ImageReader
    _MT = MathTextParser("agg")
except Exception:  # pragma: no cover
    _MT = None
MATH_DPI = 720
MATH_SCALE = 1.12  # maths a little larger than the text around it
_math_cache = {}


def mt_clean(e):
    arg = r"\s*(\{[^{}]*\}|\\[A-Za-z]+|[^\s{}\\])"
    brace = lambda a: a if a.startswith("{") else "{" + a + "}"
    for cmd in ("binom", "frac", "dfrac", "tfrac", "dbinom"):
        e = re.sub(r"\\" + cmd + arg + arg, lambda m: "\\" + cmd + brace(m.group(1)) + brace(m.group(2)), e)
    e = re.sub(r"\\sqrt" + arg, lambda m: r"\sqrt" + brace(m.group(1)), e)
    e = re.sub(r"\\pmod" + arg, lambda m: r"\ (\mathrm{mod}\ " + brace(m.group(1)) + ")", e)
    e = re.sub(r"\\mod(?![a-zA-Z])", r"\\ \\mathrm{mod}\\ ", e)
    e = e.replace(r"\bmod", r"\ \mathrm{mod}\ ").replace(r"\dfrac", r"\frac")
    e = e.replace(r"\tfrac", r"\frac").replace(r"\dbinom", r"\binom")
    e = re.sub(r"\\(boxed|textbf)\{", "{", e)
    e = re.sub(r"\\(bigl|bigr|Bigl|Bigr|bf|displaystyle)\b", "", e)
    e = re.sub(r"\\text(rm)?\{([^}]*)\}", lambda m: r"\mathrm{" + m.group(2).replace(" ", r"\ ") + "}", e)
    e = re.sub(r"\\(le|ge|ne)(?![a-zA-Z])", r"\\\1q", e)
    e = re.sub(r"\\(sum|prod|min|max|bigcup|bigcap|bigoplus)(?=\s*[_^])", r"{\\\1}", e)
    return e


def math_img(expr, size, colour):
    """-> (ImageReader, width_pt, height_pt, depth_pt) or None when mathtext cannot parse it."""
    key = (expr, size, tuple(colour.rgb()))
    if key in _math_cache:
        return _math_cache[key]
    res = None
    if _MT is not None:
        try:
            r = _MT.parse("$" + mt_clean(expr) + "$", dpi=MATH_DPI,
                          prop=FontProperties(size=size * MATH_SCALE))
            import numpy as np
            a = np.asarray(r.image)
            rgba = np.zeros(a.shape + (4,), dtype=np.uint8)
            rgba[..., 0], rgba[..., 1], rgba[..., 2] = (int(v * 255) for v in colour.rgb())
            rgba[..., 3] = a
            k = 72.0 / MATH_DPI
            res = (ImageReader(Image.fromarray(rgba, "RGBA")), a.shape[1] * k, a.shape[0] * k,
                   r.depth * k)
        except Exception:
            res = None
    _math_cache[key] = res
    return res


def seg_width(seg):
    text, colour, font, size = seg[:4]
    if font == "MATH":
        m = math_img(text, size, colour)
        return (m[1] + 1.2 if m else pdfmetrics.stringWidth(tex(text), "Sans", size)) * seg_scale(seg)
    return pdfmetrics.stringWidth(text, font, size)


def seg_scale(seg):
    return seg[4] if len(seg) > 4 else 1.0


def rich_wrap(text, font, size, colour, width):
    """Wrap text containing $...$ maths -> list of lines, each a list of segments."""
    items = []  # (text, kind) ; kind "t" word (may end with spaces) or "m" maths
    for i, piece in enumerate(re.split(r"\$([^$]+)\$", text)):
        if i % 2:  # mathtext cannot draw '&': split there and print it as text
            parts = [re.sub(r"^(?:\s|\\[,;:!])+|(?:\s|\\[,;:!])+$", "", q) for q in re.split(r"\\&", piece)]
            for j, q in enumerate(parts):
                if j:
                    items.append((" & ", "t"))
                if q:
                    items.append((q, "m"))
            continue
        if piece[:1].isspace() and items:
            items.append((" ", "t"))
        items += [(w, "t") for w in re.findall(r"\S+\s*", piece)]
    lines, cur, cw = [], [], 0.0
    for t, kind in items:
        seg = (t, colour, "MATH" if kind == "m" else font, size)
        w = seg_width(seg)
        if kind == "m" and w > width:
            seg = seg + (width / w,)
            w = width
        if cur and cw + w > width + 0.01 and t.strip():
            lines.append(cur)
            cur, cw = [], 0.0
        if not cur and not t.strip():
            continue
        if cur and kind == "t" and cur[-1][2] == font and len(cur[-1]) == 4:
            cur[-1] = (cur[-1][0] + t,) + cur[-1][1:]
        else:
            cur.append(seg)
        cw += w
    if cur:
        lines.append(cur)
    for ln in lines:
        if ln and ln[-1][2] != "MATH":
            ln[-1] = (ln[-1][0].rstrip(),) + ln[-1][1:]
    return lines or [[]]


def card_extra(line):
    """-> (extra space above, extra below) a card line needs for tall maths."""
    up = down = 0.0
    for seg in line[2]:
        if seg[2] == "MATH":
            m = math_img(seg[0], seg[3], seg[1])
            if m:
                k = seg_scale(seg)
                up = max(up, (m[2] - m[3]) * k - seg[3] * 0.85)
                down = max(down, m[3] * k - seg[3] * 0.32)
    return max(up, 0.0), max(down, 0.0)


def line_h(kind, line, lead):
    if kind != "card":
        return lead
    a, b = card_extra(line)
    return lead + a + b


CHIPS = [  # (pattern, colour): auto-highlighted in header cards
    (re.compile(r"\b[01]-(?:based|indexed)\b|\[l, r[)\]]|\bEXCLUSIVE\b|\bexclusive\b"), IDX_C),
    (re.compile(r"(?<![A-Za-z_])O\((?:[^()]|\([^()]*\))*\)"), TIME_C),
]


def draw_chipped(c, tx, ty, text, colour, font, size):
    """drawString, but indexing / complexity tokens get a tinted chip and their own colour."""
    marks = sorted((m.start(), m.end(), col) for rx, col in CHIPS for m in rx.finditer(text))
    pos = 0
    for a, b, col in marks:
        if a < pos:
            continue
        c.setFillColor(colour)
        c.drawString(tx, ty, text[pos:a])
        tx += pdfmetrics.stringWidth(text[pos:a], font, size)
        w = pdfmetrics.stringWidth(text[a:b], font, size)
        c.setFillColor(Color(col.red, col.green, col.blue, alpha=0.16))
        c.roundRect(tx - 1.2, ty - 2, w + 2.4, size + 2.4, 1.8, stroke=0, fill=1)
        c.setFillColor(col)
        c.drawString(tx, ty, text[a:b])
        tx += w
        pos = b
    c.setFillColor(colour)
    c.drawString(tx, ty, text[pos:])


def draw_segs(c, tx, ty, segs, chips=False):
    for seg in segs:
        text, colour, font, size = seg[:4]
        if font == "MATH":
            m = math_img(text, size, colour)
            if m:
                k = seg_scale(seg)
                c.drawImage(m[0], tx + 0.6 * k, ty - m[3] * k, m[1] * k, m[2] * k, mask="auto")
                tx += (m[1] + 1.2) * k
                continue
            text, font = tex(text), "Sans"
        c.setFillColor(colour)
        c.setFont(font, size)
        if chips:
            draw_chipped(c, tx, ty, text, colour, font, size)
        else:
            c.drawString(tx, ty, text)
        tx += pdfmetrics.stringWidth(text, font, size)
    return tx


def md_inline(t, keep_math=False):
    if not keep_math:
        t = re.sub(r"\$\$?(.+?)\$\$?", lambda m: tex(m.group(1)), t)
    t = re.sub(r"\*\*(.+?)\*\*", r"\1", t)
    t = re.sub(r"`([^`]*)`", r"\1", t)
    t = re.sub(r"\[([^\]]+)\]\([^)]+\)", r"\1", t)
    return t


def md_join(text):
    """Join soft-wrapped paragraph/bullet continuation lines (outside fences and tables)."""
    text = re.sub(r"\$\$(.+?)\$\$", lambda m: "\n$" + " ".join(m.group(1).split()) + "$\n", text,
                  flags=re.S)
    text = re.sub(r"(?m)^\s*(---+|\*\*\*+)\s*$", "", text)
    out, fence = [], False
    for raw in text.splitlines():
        st = raw.strip()
        if st.startswith("```"):
            fence = not fence
            out.append(raw)
            continue
        special = (fence or not st or st.startswith(("#", "|", "-", "*", ">"))
                   or re.match(r"\d+\.\s", st))
        if not special and out and out[-1].strip() and not out[-1].strip().startswith(("#", "|", "```")):
            out[-1] = out[-1].rstrip() + " " + st
        else:
            out.append(raw)
    return "\n".join(out)


def md_card(text):
    out, fence, width = [], False, COL_W - 2 * PAD
    for raw in md_join(text).splitlines():
        if raw.strip().startswith("```"):
            fence = not fence
            continue
        if fence or raw.lstrip().startswith("|"):
            if re.fullmatch(r"\s*\|[\s|:-]+\|?\s*", raw):
                continue
            for w in wrap_mono(md_inline(raw.rstrip()) if not fence else raw.rstrip(), CMFS, width):
                out.append(("", 0, [(w, INK, "Mono", CMFS)]))
            continue
        if not raw.strip():
            continue
        m = re.match(r"(#+)\s*(.*)", raw)
        if m:
            if len(m.group(1)) == 1:
                continue  # file title is already shown
            if out:
                out.append(("", 0, []))
            for segs in rich_wrap(md_inline(m.group(2), True), "SansB", 8.4, BLUE, width):
                out.append(("", 0, segs))
            continue
        m = re.match(r"(\s*)([-*]|\d+\.)\s+(.*)", raw)
        ind, bullet, body = (len(m.group(1)), m.group(2), m.group(3)) if m else (0, "", raw.strip())
        bullet = "•" if bullet in ("-", "*") else bullet
        x = 4 + ind * 3 if bullet else 0
        bw = pdfmetrics.stringWidth(bullet + " ", "SansB", CFS) if bullet else 0
        for i, segs in enumerate(rich_wrap(md_inline(body, True), "Sans", CFS, INK,
                                           width - x - bw - 2)):
            if i == 0 and bullet:
                out.append(("", x, [(bullet + " ", BLUE, "SansB", CFS)] + segs))
            else:
                out.append(("", x + bw, segs))
    while out and not out[-1][2]:
        out.pop()
    return out


def is_extra(f):
    return bool(CORE) and f.suffix == ".cpp" and f.stem not in CORE


def sources(with_examples):
    files = []
    for d in sorted(ROOT.glob("[0-9][0-9]_*")):  # per section: core (starred) first, then extras
        files += [(d.name, f) for f in sorted(d.glob("*.cpp"), key=lambda f: (is_extra(f), f.stem))]
    if with_examples:
        for d in sorted((ROOT / "examples").glob("[0-9][0-9]_*")):
            files += [("examples/" + d.name, f) for f in sorted(d.glob("*.cpp"))]
    notes = ROOT / "notes"
    order = ["Troubleshoot", "Formulas", "Modelling_Cards", "Combinatorics",
             "Stars_and_Bars_with_Upper_Bound", "Bits", "Divisability_Rules", "Geometry", "Subarray_Hashing", "FFT_Apps", "Fast_NTT",
             "Knowledge", "Lambda"]
    mds = sorted(notes.glob("*.md"), key=lambda f: (order.index(f.stem) if f.stem in order else 99,
                                                      f.stem))
    files += [("11_Notes", f) for f in mds]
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

    sec_no, sub_no, section, extras_open = 0, 0, None, False
    for sec, f in files:
        if sec != section:
            section, sec_no, sub_no, extras_open = sec, sec_no + 1, 0, False
            new_page(pretty(sec))
            page["items"].append(("section", col, y, f"{sec_no}", pretty(sec)))
            toc.append(("section", f"{sec_no}", pretty(sec), len(pages) - 1, f"s{sec_no}", ""))
            y -= 26
        if not extras_open and is_extra(f) and not sec.startswith("examples/"):
            extras_open = True
            if y - 14 - 60 < BOT:
                next_col()
            n_extra = sum(1 for s2, f2 in files if s2 == sec and is_extra(f2))
            page["items"].append(("sub", col, y, f"x{sec_no}", "Extras", n_extra))
            toc.append(("sub", "", "Extras", len(pages) - 1, f"x{sec_no}", ""))
            y -= 26
        sub_no += 1
        text = f.read_text()
        if f.suffix == ".md":
            blocks = [("card", md_card(text), CLEAD)]
        else:
            hl, body = split_header(text)
            blocks = [("card", header_card(hl, f.stem, is_extra(f)), CLEAD), ("box", code_lines(body), LEAD)]
        blocks = [b for b in blocks if b[1]]
        first_h = min(len(blocks[0][1]), 8) * blocks[0][2] if blocks else 0
        if y - 16 - first_h - 2 * PAD < BOT:
            next_col()
        key = f"t{sec_no}_{sub_no}"
        num = f"{sec_no}.{sub_no}"
        st = "" if f.suffix == ".md" else status.get(f.stem, "")
        page["items"].append(("title", col, y, num, f.stem, st,
                              code_hash(text), key))
        toc.append(("title", num, f.stem, len(pages) - 1, key, st))
        y -= 15
        for bi, (kind, lines, lead) in enumerate(blocks):
            i = 0
            while i < len(lines):
                room, used = 0, 0.0
                while i + room < len(lines):
                    h = line_h(kind, lines[i + room], lead)
                    if y - used - h - 2 * PAD < BOT:
                        break
                    used += h
                    room += 1
                if room < 3 and room < len(lines) - i:
                    next_col()
                    continue
                chunk = lines[i:i + room]
                page["items"].append((kind, col, y, chunk, i > 0, i + room < len(lines)))
                gap = 4 if kind == "card" and bi + 1 < len(blocks) else 9
                y -= used + 2 * PAD + gap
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
            c.drawString(x + pdfmetrics.stringWidth(num, "SansB", 15) + 8, y - 14, name)
            c.setStrokeColor(BLUE)
            c.setLineWidth(1.2)
            c.line(x, y - 19, x + COL_W, y - 19)
        elif kind == "sub":  # grey band: "EXTRAS  Range Query" ... "n more · less likely at ACPC"
            _, _, _, key, name, n_extra = it
            c.bookmarkPage(key, fit="XYZ", top=y + 4)
            c.addOutlineEntry(f"{name}  ({page['section']})", key, level=1)
            c.setFillColor(SUB_BG)
            c.roundRect(x, y - 18, COL_W, 17, 4, stroke=0, fill=1)
            c.setFillColor(SUB_INK)
            c.roundRect(x, y - 18, 2.5, 17, 1.2, stroke=0, fill=1)
            c.setFont("SansB", 8.5)
            c.drawString(x + 10, y - 12.5, " ".join(name.upper()))
            tx = x + 16 + pdfmetrics.stringWidth(" ".join(name.upper()), "SansB", 8.5)
            c.setFillColor(SUB_TXT)
            c.setFont("Sans", 8.5)
            c.drawString(tx, y - 12.5, page["section"])
            c.setFont("Sans", 7)
            c.drawRightString(x + COL_W - 6, y - 12, f"{n_extra} more · less likely at ACPC")
        elif kind == "title":
            _, _, _, num, name, st, h, key = it
            c.bookmarkPage(key, fit="XYZ", top=y + 4)
            c.addOutlineEntry(f"{num}  {name}", key, level=1)
            c.setFillColor(BLUE)
            c.setFont("SansB", 9.5)
            c.drawString(x, y - 10, num)
            c.drawString(x + 28, y - 10, name.replace("_", " "))
            if name in CORE:
                c.setFillColor(GOLD)
                c.drawString(x + 32 + pdfmetrics.stringWidth(name.replace("_", " "), "SansB", 9.5),
                             y - 10, "★")
            c.setFont("Mono", 6.5)
            c.setFillColor(GREYT)
            c.drawRightString(x + COL_W, y - 10, h)
            if st:
                label = {"ok": "verified", "new": "tested"}.get(st, st)
                tw = pdfmetrics.stringWidth(label, "SansB", 6) + 8
                px = x + COL_W - 34 - tw
                c.setFillColor(OK if st == "ok" else TESTED)
                c.roundRect(px, y - 12, tw, 9, 3, stroke=0, fill=1)
                c.setFillColor(Color(1, 1, 1))
                c.setFont("SansB", 6)
                c.drawCentredString(px + tw / 2, y - 9.5, label)
        elif kind == "card":
            _, _, _, chunk, cont_top, cont_bot = it
            hgt = sum(line_h("card", ln, CLEAD) for ln in chunk) + 2 * PAD - 2
            by = y - hgt
            c.setFillColor(CARD_BG)
            c.setStrokeColor(CARD_LN)
            c.setLineWidth(0.6)
            c.roundRect(x, by, COL_W, hgt, 4, stroke=1, fill=1)
            c.setFillColor(BLUE)
            c.rect(x, by + 2, 2.2, hgt - 4, stroke=0, fill=1)
            top = y - PAD + 0.5
            for ln in chunk:
                label, xoff, segs = ln
                up, down = card_extra(ln)
                ty = top - CFS - up
                if label:
                    c.setFillColor(LABEL_C.get(label, BLUE))
                    c.setFont("SansB", 7)
                    c.drawString(x + PAD + 2, ty, label)
                draw_segs(c, x + PAD + 2 + xoff, ty, segs, chips=True)
                top -= CLEAD + up + down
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
            c.drawString(M + 260, TOP - 14, "Every file assumes #include <bits/stdc++.h> and "
                         "using namespace std; and compiles after #define int long long.")
            c.drawString(M + 260, TOP - 24, "verified = brute-force test or judge AC.   tested = "
                         "brute-force stress test (tests/sweep), no judge AC yet.")
            c.setFillColor(GOLD)
            c.drawString(M + 260, TOP - 34, "★ = core: most likely at ACPC, find these first. "
                         "Keyword Index starts with \"Pick this first\".")
            c.setFillColor(GREYT)
            c.drawString(M + 260, TOP - 44, "Each section lists its core templates first, then "
                         "its Extras (less likely at ACPC).")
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
                elif kind == "sub":
                    c.setFillColor(SUB_BG)
                    c.roundRect(x - 2, y - 2.5, cw + 4, 9, 2, stroke=0, fill=1)
                    c.setFillColor(SUB_INK)
                    c.setFont("SansB", 6.5)
                    c.drawString(x + 2, y, " ".join(name.upper()))
                    c.linkRect("", key, (x, y - 2, x + cw, y + 7), relative=0)
                    y -= 9.2
                else:
                    c.setFont("Sans", 7.2)
                    c.setFillColor(GREYT)
                    c.drawString(x, y, num)
                    c.setFillColor(INK)
                    label = name.replace("_", " ")
                    c.drawString(x + 25, y, label)
                    lw = pdfmetrics.stringWidth(label, "Sans", 7.2) + 3  # room for 2-digit section numbers
                    if name in CORE:
                        c.setFillColor(GOLD)
                        c.setFont("SansB", 7.2)
                        c.drawString(x + 24 + lw, y, "★")
                        c.setFont("Sans", 7.2)
                        lw += 8
                    if st == "new":
                        c.setFillColor(TESTED)
                        c.circle(x + 26 + lw, y + 2.3, 1.3, stroke=0, fill=1)
                    c.setFillColor(INK)
                    c.drawRightString(x + cw, y, str(pno))
                    c.setStrokeColor(Color(0.85, 0.86, 0.88))
                    c.setDash(0.5, 1.5)
                    lx = x + 30 + lw
                    c.line(lx, y + 1, x + cw - 14, y + 1)
                    c.setDash()
                    c.linkRect("", key, (x, y - 2, x + cw, y + 7), relative=0)
                    y -= 9.2
        c.showPage()


# ---------- keyword index (tools/keyword_index.txt: "# Topic" / "phrase -> Stem, Stem2") ---------
IFS, ILEAD = 7.5, 8.9


def index_entries(known):
    f = ROOT / "tools" / "keyword_index.txt"
    if not f.exists():
        return []
    out = []
    for raw in f.read_text().splitlines():
        line = raw.strip()
        if not line or line.startswith("//"):
            continue
        if line.startswith("#"):
            out.append(("topic", line.lstrip("#").strip(), []))
        elif "->" in line:
            phrase, targets = line.rsplit("->", 1)
            stems = [t.strip() for t in targets.split(",") if t.strip() in known]
            if stems:
                out.append(("entry", phrase.strip(), stems))
    return out


def index_layout(entries):
    cw = (W - 2 * M - 2 * GAP) / 3
    tw = cw * 0.38
    pages, cols, y = [], [], None
    first_top = TOP - 34

    def new_col():
        nonlocal y
        if not pages or len(pages[-1]) == 3:
            pages.append([])
        pages[-1].append([])
        y = first_top if len(pages) == 1 else TOP - 4

    new_col()
    for kind, text, stems in entries:
        if kind == "topic":
            h, lines = 18, []
        else:
            lines = wrap(text, "Sans", IFS, cw - tw - 12)
            h = max(len(lines), len(stems)) * ILEAD + 3
        if y - h < BOT + 4 or (kind == "topic" and y - h - 3 * ILEAD < BOT):
            new_col()
        pages[-1][-1].append((kind, text, stems, lines, y))
        y -= h
    return pages


def draw_index(c, pages, team, first_no, total, where):
    cw = (W - 2 * M - 2 * GAP) / 3
    tw = cw * 0.38
    for pi, cols in enumerate(pages):
        draw_header(c, first_no + pi, total, "Keyword Index", team)
        if pi == 0:
            c.bookmarkPage("kindex")
            c.addOutlineEntry("Keyword Index", "kindex", level=0)
            c.setFillColor(BLUE)
            c.setFont("SansB", 15)
            c.drawString(M, TOP - 16, "Keyword Index")
            c.setFillColor(GREYT)
            c.setFont("Sans", 7.5)
            c.drawString(M + 130, TOP - 16, "What the statement says  ->  template and page "
                         "(click to jump).  ★ = core.  Start with \"Pick this first\".")
        for ci, col in enumerate(cols):
            x = M + ci * (cw + GAP)
            row = 0
            for kind, text, stems, lines, y in col:
                if kind == "topic":
                    row = 0
                    c.setFillColor(BLUE)
                    c.roundRect(x - 3, y - 13, cw + 6, 13, 2.5, stroke=0, fill=1)
                    c.setFillColor(Color(1, 1, 1))
                    c.setFont("SansB", 9)
                    c.drawString(x + 2, y - 9.8, text)
                    continue
                hgt = max(len(lines), len(stems)) * ILEAD + 3
                if row % 2:
                    c.setFillColor(Color(0.94, 0.95, 0.98))
                    c.rect(x - 3, y - hgt, cw + 6, hgt, stroke=0, fill=1)
                row += 1
                ty = y - IFS - 1.5
                c.setFillColor(INK)
                c.setFont("Sans", IFS)
                for i, ln in enumerate(lines):
                    c.drawString(x, ty - i * ILEAD, ln)
                for i, st in enumerate(stems):
                    pg, key = where[st]
                    yy = ty - i * ILEAD
                    c.setFillColor(BLUE)
                    name = st.replace("notes/", "").replace("_", " ")
                    fs = IFS - 0.3
                    while pdfmetrics.stringWidth(name, "SansB", fs) > tw - 19 and fs > 4.9:
                        fs -= 0.1
                    while pdfmetrics.stringWidth(name, "SansB", fs) > tw - 19 and len(name) > 4:
                        name = name[:-2] + "…"
                    c.setFont("SansB", fs)
                    c.drawString(x + cw - tw, yy, name)
                    if st in CORE:
                        c.setFillColor(GOLD)
                        c.setFont("SansB", IFS - 0.5)
                        c.drawString(x + cw - tw - 8, yy, "★")
                    c.setFillColor(INK)
                    c.setFont("SansB", IFS)
                    c.drawRightString(x + cw, yy, str(pg))
                    c.linkRect("", key, (x + cw - tw, yy - 2, x + cw, yy + 7), relative=0)
        c.showPage()


def main():
    args = sys.argv[1:]
    out = Path(args[args.index("-o") + 1]) if "-o" in args else ROOT / "notebook.pdf"
    team = args[args.index("--team") + 1] if "--team" in args else "CP-Template"
    global CORE
    CORE = core_set()
    files = sources("--examples" in args)
    pages, toc = layout(files, readme_status())
    notes_no = next((r[1] for r in toc if r[0] == "section" and r[2] == "Notes"), None)
    notes_keys = {r[4] for r in toc if r[0] == "title" and notes_no and r[4].startswith(f"t{notes_no}_")}
    tpages = toc_layout(toc, 0)
    titles = {}
    for r in toc:  # plain stem = template (.cpp wins); "notes/Stem" = the notes page
        if r[0] == "title":
            titles.setdefault(r[2], (r[3], r[4]))
            if r[4] in notes_keys:
                titles["notes/" + r[2]] = (r[3], r[4])
    ipages = index_layout(index_entries(titles))
    front = len(tpages) + len(ipages)
    total = front + len(pages)
    where = {st: (pg + front + 1, key) for st, (pg, key) in titles.items()}
    c = canvas.Canvas(str(out), pagesize=(W, H))
    c.setTitle(f"{team} - Team Notebook")
    c.showOutline()
    draw_toc(c, tpages, team, front, total)
    if ipages:
        draw_index(c, ipages, team, len(tpages) + 1, total, where)
    for i, p in enumerate(pages):
        draw_page(c, p, team, front + i + 1, total)
        c.showPage()
    c.save()
    print(f"{out}: {total} pages ({len(tpages)} contents, {len(ipages)} index), {sum(1 for t in toc if t[0] == 'title')} files")


if __name__ == "__main__":
    main()
