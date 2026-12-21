#!/usr/bin/env python3
"""
Builds one book from books/<book>/ into web/<book>/ using pandoc.

Book-specific configuration is read from books/<book>/book.json.

Pandoc is used only to convert each chapter's Markdown body to HTML.
The surrounding page shell (sidebar, prev/next, head, etc.) is written
in Python directly from formats/html/template.html, which keeps raw HTML
out of pandoc variables (pandoc HTML-escapes template variables).

Inputs:
    books/<book>/<lang>/        chapter Markdown + summary.md
    books/<book>/exercises/     copied to the output with generated listings
    books/<book>/projects/      copied to the output with generated listings
    formats/html/               page template and web stylesheet
    formats/pdf/                print stylesheet
    formats/strings.json        interface text per language
    site/book.htaccess          Apache rules for each book directory
    site/site.json              site settings (PDF name prefix, licenses)
    site/licenses/              code license text, copied into exercises/ and projects/

Output layout under web/<book>/:
    <lang>/                     built pages, and a Markdown copy (<page>.md) of each
                                page whose source exists
    assets/                     stylesheets
    index.html                  language picker
    <book>-files.zip            exercises/ and projects/ for download

PDFs and print.html are only replaced by --pdf; other builds keep them.

Usage:
    python3 engine/build.py <book>              rebuild all languages
    python3 engine/build.py <book> --lang en    rebuild English only
    python3 engine/build.py <book> --pdf DIR    also rebuild print.html, and write one PDF
                                                per language to DIR (outside web/)
    python3 engine/build.py <book> --out DIR    write to DIR, not web/<book>/
"""

import argparse
import datetime
import fnmatch
import hashlib
import html as _html
import json
import re
import shutil
import subprocess
import sys

from release import book_release, release_html
import zipfile
from html.parser import HTMLParser
from pathlib import Path
from urllib.parse import urljoin

_parser = argparse.ArgumentParser(description="Build one book.")
_parser.add_argument("book", help="directory name under books/")
_parser.add_argument("--lang", help="build only this language")
_parser.add_argument("--pdf", type=Path, metavar="DIR",
                     help="also build print.html, and write PDFs to DIR (outside web/)")
_parser.add_argument("--out", type=Path, help="output directory (default: web/<book>/)")
_args = _parser.parse_args()

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "books" / _args.book
if not re.fullmatch(r"[a-z0-9][a-z0-9-]*", _args.book) or not (SRC / "book.json").is_file():
    sys.exit(f"error: not a book: {_args.book}")

FORMATS = ROOT / "formats"
BOOK_OUT = _args.out.resolve() if _args.out else ROOT / "web" / _args.book
PDF_DIR = _args.pdf.resolve() if _args.pdf else None
if PDF_DIR and PDF_DIR.is_relative_to(ROOT / "web"):
    sys.exit(f"error: PDFs must not go in web/, which is deployed as is: {PDF_DIR}")
TEMPLATE = FORMATS / "html" / "template.html"
VERSION_FILE = SRC / "version"
VERSION, RELEASE_DATE = book_release(SRC)
ASSETS_OUT = BOOK_OUT / "assets"

_config = json.loads((SRC / "book.json").read_text(encoding="utf-8"))
BOOK_TITLE = _config["title"]
SUPPORTED_LANGS = _config["languages"]
LANG_NAMES = _config["lang_names"]
BOOK_SUBTITLE = _config["subtitle"]

_site = json.loads((ROOT / "site" / "site.json").read_text(encoding="utf-8"))
PDF_BASENAME = f"{_site['pdf_prefix']}-{_args.book}"
BASE_URL = _site["base_url"].rstrip("/")
SITE_NAME = _site["site_name"]
AUTHOR = _site["author"]
SHARE_IMAGE_ALT = _site["share_image_alt"]
BOOK_KEYWORDS = _config.get("keywords", {})
CONTENT_LICENSE = _site["license"]["content"]
CODE_LICENSE = _site["license"]["code"]
CODE_LICENSE_FILE = ROOT / "site" / CODE_LICENSE["file"]
LICENSE_NAME = "license.txt"   # written into each copied exercises/ and projects/

STRINGS = json.loads((FORMATS / "strings.json").read_text(encoding="utf-8"))
_missing = [lang for lang in SUPPORTED_LANGS if lang not in STRINGS]
if _missing:
    sys.exit(f"error: no entry in formats/strings.json for: {', '.join(_missing)}")
_missing = [lang for lang in SUPPORTED_LANGS if "reader" not in STRINGS[lang]]
if _missing:
    sys.exit(f"error: no \"reader\" strings in formats/strings.json for: {', '.join(_missing)}")

CHROME_CANDIDATES = ["google-chrome", "google-chrome-stable", "chromium",
                     "chromium-browser", "chrome"]

SOURCE_DIRS = ["exercises", "projects"]
_IGNORE_PATTERNS = ("__pycache__", "*.pyc", "*.pyo", "*.swp", "*.swo", ".DS_Store")
_COPY_IGNORE = shutil.ignore_patterns(*_IGNORE_PATTERNS)
ARCHIVE_NAME = f"{_args.book}-files.zip"


def parse_summary(text):
    """
    Parses summary.md into:
        sections: [{"title": str|None, "items": [item, ...]}, ...]
        flat:     ordered [(title, href), ...] for prev/next navigation
    """
    sections = []
    flat = []
    current_section = {"title": None, "items": []}
    sections.append(current_section)
    stack = [current_section["items"]]

    intro_re = re.compile(r"^\[([^\]]+)\]\(([^)]+)\)\s*$")
    h2_re = re.compile(r"^##\s+(.+?)\s*$")
    item_re = re.compile(r"^(\s*)-\s+\[([^\]]+)\]\(([^)]+)\)\s*$")

    for raw_line in text.splitlines():
        line = raw_line.rstrip()
        if not line.strip():
            continue
        if line.startswith("# "):
            continue

        m = intro_re.match(line)
        if m and current_section["title"] is None and not current_section["items"]:
            title, href = m.group(1), m.group(2)
            current_section["items"].append({"title": title, "href": href, "children": []})
            flat.append((title, href))
            continue

        m = h2_re.match(line)
        if m:
            current_section = {"title": m.group(1), "items": []}
            sections.append(current_section)
            stack = [current_section["items"]]
            continue

        m = item_re.match(line)
        if m:
            indent_spaces = len(m.group(1).expandtabs(4))
            depth = indent_spaces // 4
            title, href = m.group(2), m.group(3)
            item = {"title": title, "href": href, "children": []}
            while len(stack) > depth + 1:
                stack.pop()
            while len(stack) < depth + 1:
                parent_list = stack[-1]
                if not parent_list:
                    parent_list.append({"title": "", "href": "", "children": []})
                stack.append(parent_list[-1]["children"])
            stack[-1].append(item)
            flat.append((title, href))
            continue

    return sections, flat


def md_to_html_name(href):
    return href[:-3] + ".html" if href.endswith(".md") else href


def is_solution(href):
    """Homework solution pages are kept out of the sidebar. They stay
    reachable through the in-page link at the end of each chapter and
    through the prev/next pager."""
    return "-solutions." in href


def highlight_href_for(href):
    """When viewing a solution page, highlight (and keep open) its parent
    chapter in the sidebar, since the solution itself is not listed."""
    if href.endswith("-solutions.md"):
        return href.replace("-solutions.md", ".md")
    return href


def render_items(items, current_href):
    rendered = []
    for item in items:
        if is_solution(item["href"]):
            continue
        href_html = md_to_html_name(item["href"])
        cls = ' class="current"' if item["href"] == current_href else ""
        line = f'<li><a href="{href_html}"{cls}>{escape_text(item["title"])}</a>'
        kids = [c for c in item["children"] if not is_solution(c["href"])]
        if kids:
            line += render_items(kids, current_href)
        line += "</li>"
        rendered.append(line)
    if not rendered:
        return ""
    return "<ul>\n" + "\n".join(rendered) + "\n</ul>"


def section_contains(section, current_href):
    """True if the current page lives under this section (chapter or its
    solution), so the section starts expanded."""
    def walk(items):
        for it in items:
            if it["href"] == current_href:
                return True
            if walk(it["children"]):
                return True
        return False
    return walk(section["items"])


def render_sidebar(sections, current_href):
    parts = []
    for section in sections:
        items_html = render_items(section["items"], current_href)
        if not section["title"]:
            if items_html:
                parts.append(items_html)
            continue
        open_attr = " open" if section_contains(section, current_href) else ""
        parts.append(
            f'<details class="nav-section"{open_attr}>'
            f'<summary>{escape_text(section["title"])}</summary>'
            f'{items_html}</details>'
        )
    return "\n".join(parts)


def escape_text(s):
    return (s.replace("&", "&amp;")
             .replace("<", "&lt;")
             .replace(">", "&gt;"))


def extract_title(md_text):
    """Title is the first level-1 heading. Falls back to '' if absent."""
    for line in md_text.splitlines():
        m = re.match(r"^#\s+(.+?)\s*$", line)
        if m:
            return m.group(1)
    return ""


# ---------------------------------------------------------------------------
# Flowchart generator: turns a ```flowchart DSL block into inline SVG.
#
# DSL (one statement per line):
#   N <id> <shape> <row> <col> <text>   shape = oval | action | decision
#   E <from> <to> [label=word] [route=back]
# Nodes are placed on a grid (row, col); use '|' in text for a line break.
# Edges route automatically: straight down (same column), out-to-the-side
# then down (different column), or via the left lane when route=back / the
# target sits above the source (loops). No external libraries.
# ---------------------------------------------------------------------------
FC_PAD = 42
FC_COLW = 210
FC_ROWH = 96
FC_CHARW = 7.2
FC_LINEH = 17
FC_PADX = 15
FC_PADY = 11
FC_MINW = 64
FC_MINH = 40
FC_LANE = 16


def _fc_parse(dsl):
    nodes, edges, order = {}, [], []
    for raw in dsl.splitlines():
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        p = line.split()
        if p[0] == "N" and len(p) >= 6:
            nodes[p[1]] = dict(shape=p[2], row=int(p[3]), col=int(p[4]),
                               text=" ".join(p[5:]))
            order.append(p[1])
        elif p[0] == "E" and len(p) >= 3:
            label, route = None, None
            for opt in p[3:]:
                if opt.startswith("label="):
                    label = opt[6:].replace("_", " ")
                elif opt.startswith("route="):
                    route = opt[6:]
            edges.append(dict(frm=p[1], to=p[2], label=label, route=route))
    return nodes, edges, order


def _fc_geo(nodes):
    geo = {}
    for nid, n in nodes.items():
        lines = n["text"].split("|")
        w = max((len(s) for s in lines), default=1) * FC_CHARW + 2 * FC_PADX
        h = len(lines) * FC_LINEH + 2 * FC_PADY
        if n["shape"] == "decision":
            w += 34
            h += 16
        geo[nid] = dict(cx=FC_PAD + n["col"] * FC_COLW,
                        cy=FC_PAD + n["row"] * FC_ROWH,
                        w=max(w, FC_MINW), h=max(h, FC_MINH),
                        lines=lines, shape=n["shape"])
    return geo


def _fc_edge_svg(a, b, e):
    is_back = e["route"] == "back" or (e["route"] is None and b["cy"] < a["cy"])
    if e["route"] == "down":
        # exit the bottom, drop straight down in the source column to the
        # target's row, then turn into the target's nearest side.
        nearx = b["cx"] + b["w"] / 2 if a["cx"] > b["cx"] else b["cx"] - b["w"] / 2
        pts = [(a["cx"], a["cy"] + a["h"] / 2), (a["cx"], b["cy"]),
               (nearx, b["cy"])]
    elif is_back:
        pts = [(a["cx"] - a["w"] / 2, a["cy"]), (FC_LANE, a["cy"]),
               (FC_LANE, b["cy"]), (b["cx"] - b["w"] / 2, b["cy"])]
    elif abs(a["cx"] - b["cx"]) < 1:
        pts = [(a["cx"], a["cy"] + a["h"] / 2), (b["cx"], b["cy"] - b["h"] / 2)]
    else:
        ex = a["cx"] - a["w"] / 2 if b["cx"] < a["cx"] else a["cx"] + a["w"] / 2
        pts = [(ex, a["cy"]), (b["cx"], a["cy"]), (b["cx"], b["cy"] - b["h"] / 2)]
    d = "M " + " L ".join(f"{x:.1f},{y:.1f}" for x, y in pts)
    out = f'<path class="fc-edge" d="{d}" fill="none" marker-end="url(#fc-arrow)"/>'
    if e["label"]:
        mx, my = (pts[0][0] + pts[1][0]) / 2, (pts[0][1] + pts[1][1]) / 2
        out += (f'<text class="fc-label" x="{mx:.0f}" y="{my - 4:.0f}" '
                f'text-anchor="middle">{_html.escape(e["label"])}</text>')
    return out


def _fc_node_svg(g):
    cx, cy, w, h = g["cx"], g["cy"], g["w"], g["h"]
    if g["shape"] == "oval":
        shape = (f'<ellipse class="fc-term" cx="{cx:.0f}" cy="{cy:.0f}" '
                 f'rx="{w / 2:.0f}" ry="{h / 2:.0f}"/>')
    elif g["shape"] == "decision":
        shape = (f'<polygon class="fc-decision" points="'
                 f'{cx:.0f},{cy - h / 2:.0f} {cx + w / 2:.0f},{cy:.0f} '
                 f'{cx:.0f},{cy + h / 2:.0f} {cx - w / 2:.0f},{cy:.0f}"/>')
    else:
        shape = (f'<rect class="fc-action" x="{cx - w / 2:.0f}" '
                 f'y="{cy - h / 2:.0f}" width="{w:.0f}" height="{h:.0f}" rx="6"/>')
    n = len(g["lines"])
    top = cy - (n - 1) * FC_LINEH / 2
    spans = "".join(
        f'<tspan x="{cx:.0f}" y="{top + i * FC_LINEH:.1f}">{_html.escape(s)}</tspan>'
        for i, s in enumerate(g["lines"]))
    text = (f'<text class="fc-text" text-anchor="middle" '
            f'dominant-baseline="central">{spans}</text>')
    return shape + text


def render_flowchart(dsl):
    nodes, edges, order = _fc_parse(dsl)
    if not nodes:
        return ""
    geo = _fc_geo(nodes)
    valid = [e for e in edges if e["frm"] in geo and e["to"] in geo]
    has_back = any(e["route"] == "back"
                   or (e["route"] is None and geo[e["to"]]["cy"] < geo[e["frm"]]["cy"])
                   for e in valid)
    margin = 14
    min_x = min(g["cx"] - g["w"] / 2 for g in geo.values())
    if has_back:
        min_x = min(min_x, FC_LANE)
    min_y = min(g["cy"] - g["h"] / 2 for g in geo.values())
    max_x = max(g["cx"] + g["w"] / 2 for g in geo.values())
    max_y = max(g["cy"] + g["h"] / 2 for g in geo.values())
    min_x -= margin
    min_y -= margin
    vw = (max_x + margin) - min_x
    vh = (max_y + margin) - min_y
    parts = [f'<div class="flowchart"><svg class="fc" width="{vw:.0f}" '
             f'height="{vh:.0f}" viewBox="{min_x:.0f} {min_y:.0f} '
             f'{vw:.0f} {vh:.0f}" role="img" '
             f'xmlns="http://www.w3.org/2000/svg">',
             '<defs><marker id="fc-arrow" markerWidth="10" markerHeight="10" '
             'refX="8" refY="3" orient="auto"><path d="M0,0 L8,3 L0,6 Z" '
             'class="fc-arrowhead"/></marker></defs>']
    for e in edges:
        if e["frm"] in geo and e["to"] in geo:
            parts.append(_fc_edge_svg(geo[e["frm"]], geo[e["to"]], e))
    for nid in order:
        parts.append(_fc_node_svg(geo[nid]))
    parts.append('</svg></div>')
    return "\n".join(parts)


_FC_BLOCK = re.compile(r"^```flowchart[ \t]*\n(.*?)\n```[ \t]*$",
                       re.MULTILINE | re.DOTALL)


def preprocess_flowcharts(md_text):
    return _FC_BLOCK.sub(lambda m: render_flowchart(m.group(1)), md_text)


_TABLE_BLOCK = re.compile(r"<table[ >].*?</table>", re.DOTALL)


def wrap_tables(html_text):
    """Wrap each table in a horizontally scrollable container so wide
    tables scroll instead of cramping or overflowing on narrow screens."""
    return _TABLE_BLOCK.sub(
        lambda m: f'<div class="table-wrap">{m.group(0)}</div>', html_text)


# Pandoc can wrap the line between "<a" and "href".
_SRC_LINK = re.compile(r'<a\s+href="(\.\./(?:exercises|projects)/[^"]*)">')


def mark_source_links(html_text):
    """Links to exercise and project files get the src-link style and open
    in a new tab."""
    return _SRC_LINK.sub(
        r'<a class="src-link" href="\1" target="_blank" rel="noopener">', html_text)


# Inline code naming a file or directory in exercises/ or projects/.
_SRC_PATH = re.compile(r"(?<![\w./-])(?:exercises|projects)/[\w.+/-]*")
_SKIP_FOR_PATH_LINKS = re.compile(r"(<pre\b.*?</pre>|<a\b.*?</a>)", re.DOTALL)
_INLINE_CODE = re.compile(r"<code>([^<]*)</code>")


def _src_anchor(path, inner):
    return (f'<a class="src-link" href="../{path}" target="_blank" '
            f'rel="noopener">{inner}</a>')


def _link_inline_code(match):
    text = match.group(1)
    found = _SRC_PATH.findall(text)
    if not found:
        return match.group(0)
    resolved = {}
    for path in found:
        resolved[path] = ".." not in path.split("/") and (SRC / path).exists()
        if not resolved[path]:
            print(f"warning: no such source path: {path}", file=sys.stderr)
    if text in resolved:
        return _src_anchor(text, match.group(0)) if resolved[text] else match.group(0)
    linked = _SRC_PATH.sub(
        lambda m: _src_anchor(m.group(0), m.group(0)) if resolved[m.group(0)] else m.group(0),
        text)
    return f"<code>{linked}</code>"


def link_source_paths(html_text):
    """Inline code naming an existing exercises/ or projects/ path becomes a
    source link. Code blocks stay as they are, and so does code already in a link."""
    parts = _SKIP_FOR_PATH_LINKS.split(html_text)
    parts[::2] = [_INLINE_CODE.sub(_link_inline_code, part) for part in parts[::2]]
    return "".join(parts)


def pandoc_body(md_path):
    """Convert a single markdown file to an HTML body fragment."""
    text = preprocess_flowcharts(Path(md_path).read_text(encoding="utf-8"))
    cmd = [
        "pandoc",
        "--from", "gfm+definition_lists+fenced_divs+raw_html",
        "--to", "html5",
        "--highlight-style", "tango",
        # Keep tabs in code: a Makefile recipe line must start with a tab.
        "--preserve-tabs",
    ]
    result = subprocess.run(cmd, input=text, capture_output=True, text=True)
    if result.returncode != 0:
        print(f"pandoc failed for {md_path}:", file=sys.stderr)
        print(result.stderr, file=sys.stderr)
        sys.exit(1)
    return link_source_paths(mark_source_links(wrap_tables(result.stdout)))


# Page links in Markdown: a bare file name, no directory or scheme.
_MD_PAGE_LINK = re.compile(r"(\]\()([\w.-]+?)\.(?:md|html)(#[^)\s]*)?\)")
_MD_FENCE = re.compile(r"(^[ \t]*```.*?^[ \t]*```[^\n]*$)", re.MULTILINE | re.DOTALL)


def markdown_copy(md_text, lang_src):
    """Source Markdown as published next to the HTML page. Links to other
    pages point at their .md copy when the source exists, else at the .html
    page (a stub). Fenced code is left as it is."""
    def fix(m):
        name, anchor = m.group(2), m.group(3) or ""
        ext = "md" if (lang_src / f"{name}.md").exists() else "html"
        return f"{m.group(1)}{name}.{ext}{anchor})"
    parts = _MD_FENCE.split(md_text)
    parts[::2] = [_MD_PAGE_LINK.sub(fix, part) for part in parts[::2]]
    return "".join(parts)


def render_pager(flat, idx):
    prev_html = '<span class="disabled">&nbsp;</span>'
    next_html = '<span class="disabled">&nbsp;</span>'
    if idx > 0:
        pt, ph = flat[idx - 1]
        prev_html = f'<a class="prev" href="{md_to_html_name(ph)}">{escape_text(pt)}</a>'
    if idx < len(flat) - 1:
        nt, nh = flat[idx + 1]
        next_html = f'<a class="next" href="{md_to_html_name(nh)}">{escape_text(nt)}</a>'
    return prev_html, next_html


def render_stub_body(lang, title, href):
    """Body HTML for a page whose source .md does not exist in this language."""
    html_name = md_to_html_name(href)
    h1 = f'<h1>{escape_text(title)}</h1>\n'
    return h1 + STRINGS[lang]["stub"].format(page=html_name) + "\n"


def render_lang_switcher(current_lang, href):
    html_name = md_to_html_name(href)
    parts = []
    for lang in SUPPORTED_LANGS:
        if lang == current_lang:
            parts.append(f'<span class="lang-current">{LANG_NAMES[lang]}</span>')
        else:
            parts.append(f'<a href="../{lang}/{html_name}">{LANG_NAMES[lang]}</a>')
    return '<div class="lang-switcher">' + ' / '.join(parts) + '</div>'


# ---------------------------------------------------------------------------
# Search and social metadata in <head>.
# ---------------------------------------------------------------------------
DESCRIPTION_MIN = 70
DESCRIPTION_MAX = 155
PARAGRAPH_MIN = 40
ROBOTS_NOINDEX = '<meta name="robots" content="noindex, follow">'
FAVICON_TAGS = [
    '<link rel="icon" href="/favicon.ico" sizes="48x48">',
    '<link rel="icon" href="/favicon.svg" type="image/svg+xml">',
    '<link rel="apple-touch-icon" href="/apple-touch-icon.png">',
]


def asset_version(path):
    """Content hash for a stylesheet URL, so browsers caching the old file
    fetch a changed one immediately."""
    return hashlib.sha256(path.read_bytes()).hexdigest()[:10]


CSS_VERSION = asset_version(FORMATS / "html" / "style.css")
PRINT_CSS_VERSION = asset_version(FORMATS / "pdf" / "print.css")
READER_JS = FORMATS / "html" / "reader.js"
READER_JS_VERSION = asset_version(READER_JS)
SHARE_IMAGE_URL = (f"{BASE_URL}/{_site['share_image']}"
                   f"?v={asset_version(ROOT / 'site' / _site['share_image'])}")


class _TopLevelParagraphs(HTMLParser):
    """Collects the text of <p> elements outside callouts, code, lists, etc."""
    SKIP = {"div", "pre", "table", "ul", "ol", "dl", "blockquote", "svg", "figure"}

    def __init__(self):
        super().__init__()
        self.paragraphs = []
        self._skip = 0
        self._current = None

    def handle_starttag(self, tag, attrs):
        if tag in self.SKIP:
            self._skip += 1
        elif tag == "p" and not self._skip:
            self._current = []

    def handle_endtag(self, tag):
        if tag in self.SKIP:
            self._skip -= 1
        elif tag == "p" and self._current is not None:
            self.paragraphs.append(" ".join("".join(self._current).split()))
            self._current = None

    def handle_data(self, data):
        if self._current is not None and not self._skip:
            self._current.append(data)


def last_sentence_end(text):
    return max(text.rfind(". "), text.rfind("? "), text.rfind("! "))


def shorten_description(text, limit):
    if text.endswith(":") and last_sentence_end(text) > 0:
        text = text[:last_sentence_end(text) + 1]
    if len(text) <= limit:
        return text
    cut = text[:limit]
    if last_sentence_end(cut) + 1 >= DESCRIPTION_MIN:
        return cut[:last_sentence_end(cut) + 1]
    return cut[:limit - 3].rsplit(" ", 1)[0] + "..."


def page_description(body_html, lang, href, title):
    """Book title plus the page's opening paragraphs, so chapters shared between
    books still get distinct descriptions. Solution pages open with labels such
    as "Sample answer.", so they use their title instead."""
    prefix = f"{BOOK_TITLE}: "
    if is_solution(href):
        return prefix + title
    parser = _TopLevelParagraphs()
    parser.feed(body_html)
    text = ""
    for paragraph in parser.paragraphs:
        if len(paragraph) < PARAGRAPH_MIN:
            continue
        text = f"{text} {paragraph}".strip()
        if len(text) >= DESCRIPTION_MIN:
            break
    if not text:
        return BOOK_SUBTITLE[lang]
    return prefix + shorten_description(text, DESCRIPTION_MAX - len(prefix))


def attr(s):
    return _html.escape(s, quote=True)


def json_ld(data):
    text = json.dumps({"@context": "https://schema.org", **data}, ensure_ascii=False)
    text = text.replace("</", "<\\/")
    return f'<script type="application/ld+json">{text}</script>'


def book_url(path=""):
    return f"{BASE_URL}/{_args.book}/{path}"


def seo_common(title, description, url, og_type, locale_lang):
    """Tags shared by every indexable book page."""
    tags = [f'<meta name="description" content="{attr(description)}">',
            f'<meta name="author" content="{attr(AUTHOR)}">']
    keywords = BOOK_KEYWORDS.get(locale_lang)
    if keywords:
        tags.append(f'<meta name="keywords" content="{attr(", ".join(keywords))}">')
    tags += [
        f'<link rel="canonical" href="{attr(url)}">',
        f'<meta property="og:site_name" content="{attr(SITE_NAME)}">',
        f'<meta property="og:type" content="{og_type}">',
        f'<meta property="og:title" content="{attr(title)}">',
        f'<meta property="og:description" content="{attr(description)}">',
        f'<meta property="og:url" content="{attr(url)}">',
        f'<meta property="og:image" content="{attr(SHARE_IMAGE_URL)}">',
        '<meta property="og:image:width" content="1200">',
        '<meta property="og:image:height" content="630">',
        f'<meta property="og:image:alt" content="{attr(SHARE_IMAGE_ALT)}">',
        '<meta name="twitter:card" content="summary_large_image">',
    ]
    return tags


def render_seo_head(lang, href, page_title, description):
    html_name = md_to_html_name(href)
    url = book_url(f"{lang}/{html_name}")
    is_root = html_name == "index.html"
    book_home = book_url(f"{lang}/index.html")

    full_title = BOOK_TITLE if page_title == BOOK_TITLE else f"{page_title} — {BOOK_TITLE}"
    tags = seo_common(full_title, description, url, "website" if is_root else "article", lang)
    tags += FAVICON_TAGS
    tags.append(f'<link rel="alternate" type="text/markdown" href="{attr(href)}">')

    locale = STRINGS[lang].get("og_locale")
    if locale:
        tags.append(f'<meta property="og:locale" content="{locale}">')
    translated = [l for l in SUPPORTED_LANGS if (SRC / l / href).exists()]
    for other in translated:
        other_locale = STRINGS[other].get("og_locale")
        if other != lang and other_locale:
            tags.append(f'<meta property="og:locale:alternate" content="{other_locale}">')
    if len(translated) > 1:
        for other in translated:
            tags.append(f'<link rel="alternate" hreflang="{other}" '
                        f'href="{attr(book_url(f"{other}/{html_name}"))}">')
        default = book_url() if is_root else book_url(f"{translated[0]}/{html_name}")
        tags.append(f'<link rel="alternate" hreflang="x-default" href="{attr(default)}">')

    crumbs = [(SITE_NAME, f"{BASE_URL}/"), (BOOK_TITLE, book_home)]
    if not is_root:
        crumbs.append((page_title, url))
    graph = [{
        "@type": "BreadcrumbList",
        "itemListElement": [
            {"@type": "ListItem", "position": i, "name": name, "item": item}
            for i, (name, item) in enumerate(crumbs, 1)],
    }]
    author = {"@type": "Person", "name": AUTHOR}
    book = {"@type": "Book", "name": BOOK_TITLE, "url": book_home, "inLanguage": lang,
            "author": author, "license": CONTENT_LICENSE["url"]}
    if is_root:
        node = {**book, "description": BOOK_SUBTITLE[lang],
                "bookFormat": "https://schema.org/EBook"}
        if VERSION:
            node["version"] = VERSION
        if RELEASE_DATE:
            node["dateModified"] = RELEASE_DATE
        graph.append(node)
    else:
        graph.append({"@type": "TechArticle", "headline": page_title, "description": description,
                      "url": url, "inLanguage": lang, "author": author,
                      "license": CONTENT_LICENSE["url"], "isPartOf": book})
    tags.append(json_ld({"@graph": graph}))
    return "\n".join("  " + t for t in tags)


def render_picker_seo_head():
    lang = SUPPORTED_LANGS[0]
    tags = seo_common(BOOK_TITLE, BOOK_SUBTITLE[lang], book_url(), "website", lang)
    tags += FAVICON_TAGS
    for code in SUPPORTED_LANGS:
        tags.append(f'<link rel="alternate" hreflang="{code}" '
                    f'href="{attr(book_url(f"{code}/index.html"))}">')
    tags.append(f'<link rel="alternate" hreflang="x-default" href="{attr(book_url())}">')
    return tags


def license_html(lang):
    """The license line under each page and on the print cover."""
    def link(lic):
        return (f'<a href="{attr(lic["url"])}" rel="license">'
                f'{escape_text(lic["name"])}</a>')
    return STRINGS[lang]["license"].format(content=link(CONTENT_LICENSE),
                                           code=link(CODE_LICENSE))


# Site languages: English at the site root, translations in <lang>/. A book
# language that is not a site language links to the English library page.
SITE_LANGS = ["en", *_site.get("translations", {})]


def reader_config(lang, href, title):
    """Settings and interface text for assets/reader.js, as JSON safe to put
    in a <script> element."""
    library = "library.html" if lang == "en" or lang not in SITE_LANGS else f"{lang}/library.html"
    data = {"page": {"book": _args.book, "lang": lang, "file": md_to_html_name(href),
                     "title": title, "bookTitle": BOOK_TITLE},
            "library": f"../../{library}",
            "strings": STRINGS[lang]["reader"]}
    return json.dumps(data, ensure_ascii=False).replace("</", "<\\/")


def render_page(template, title, sidebar_html, body_html, prev_html, next_html,
                lang, lang_switcher_html, seo_html, reader_json):
    page = template
    page = page.replace("$reader_config$", reader_json)
    page = page.replace("$reader_js_version$", READER_JS_VERSION)
    for key, text in STRINGS[lang].items():
        if key not in ("stub", "license", "reader"):
            page = page.replace(f"$t_{key}$", text)
    page_title = BOOK_TITLE if title == BOOK_TITLE else f"{title} — {BOOK_TITLE}"
    page = page.replace("$page_title$", escape_text(page_title))
    page = page.replace("$seo_head$", seo_html)
    page = page.replace("$css_version$", CSS_VERSION)
    page = page.replace("$book_title$", escape_text(BOOK_TITLE))
    page = page.replace("$title$", escape_text(title))
    page = page.replace("$root$", "../")
    page = page.replace("$lang$", lang)
    page = page.replace("$sidebar$", sidebar_html)
    page = page.replace("$body$", body_html)
    page = page.replace("$lang_switcher$", lang_switcher_html)
    page = page.replace("$license$", license_html(lang))
    # Strip the $if(prev_url)$ ... $endif$ blocks and substitute our HTML
    # for the whole prev/next anchors. Simpler than honouring pandoc's
    # template conditionals when we are not using pandoc to render.
    page = re.sub(
        r"\$if\(prev_url\)\$.*?\$else\$.*?\$endif\$",
        prev_html,
        page,
        flags=re.DOTALL,
    )
    page = re.sub(
        r"\$if\(next_url\)\$.*?\$else\$.*?\$endif\$",
        next_html,
        page,
        flags=re.DOTALL,
    )
    return page


def _dir_index_html(dir_path, rel_parts, depth):
    assets = "../" * depth + "assets/"
    book_home = "../" * depth + "index.html"

    entries = sorted(dir_path.iterdir(), key=lambda p: (p.is_file(), p.name.lower()))
    dirs  = [e for e in entries if e.is_dir()  and not e.name.startswith(".")]
    files = [e for e in entries if e.is_file() and not e.name.startswith(".")
             and e.name != "index.html" and e.suffix not in (".pyc", ".pyo", ".swp", ".swo")]

    site_home = "../" * (depth + 1) + "index.html"
    all_books = STRINGS[SUPPORTED_LANGS[0]]["all_books"]
    crumb = [f'<a href="{site_home}">{escape_text(all_books)}</a>',
             f'<a href="{book_home}">{escape_text(BOOK_TITLE)}</a>']
    for i, part in enumerate(rel_parts):
        if i < len(rel_parts) - 1:
            up = "../" * (len(rel_parts) - 1 - i) + "index.html"
            crumb.append(f'<a href="{up}">{escape_text(part)}</a>')
        else:
            crumb.append(escape_text(part))

    rows = []
    for d in dirs:
        rows.append(
            f'<li class="dir-entry dir-dir"><a href="{d.name}/">{escape_text(d.name)}/</a></li>')
    for f in files:
        rows.append(
            f'<li class="dir-entry dir-file"><a href="{f.name}">{escape_text(f.name)}</a></li>')

    title = "/".join(rel_parts)
    return (
        f'<!DOCTYPE html>\n<html lang="en">\n<head>\n'
        f'<meta charset="utf-8">\n'
        f'<meta name="viewport" content="width=device-width, initial-scale=1">\n'
        f'<title>{escape_text(title)} — {escape_text(BOOK_TITLE)}</title>\n'
        f'{ROBOTS_NOINDEX}\n'
        + "".join(tag + "\n" for tag in FAVICON_TAGS) +
        f'<link rel="stylesheet" href="{assets}style.css?v={CSS_VERSION}">\n'
        f'</head>\n<body>\n'
        f'<div class="dir-listing">\n'
        f'<nav class="dir-breadcrumb">{" / ".join(crumb)}</nav>\n'
        f'<h1>{escape_text(title)}</h1>\n'
        f'<ul class="dir-list">\n'
        + "\n".join(rows) + "\n"
        + "</ul>\n</div>\n</body>\n</html>\n"
    )


def _generate_dir_indexes(dir_path, rel_parts, depth):
    (dir_path / "index.html").write_text(
        _dir_index_html(dir_path, rel_parts, depth), encoding="utf-8")
    for entry in sorted(dir_path.iterdir()):
        if entry.is_dir() and not entry.name.startswith("."):
            _generate_dir_indexes(entry, rel_parts + [entry.name], depth + 1)


def copy_source_dirs():
    for name in SOURCE_DIRS:
        src = SRC / name
        dst = BOOK_OUT / name
        if not src.exists():
            continue
        if dst.exists():
            shutil.rmtree(dst)
        shutil.copytree(src, dst, ignore=_COPY_IGNORE)
        if (src / LICENSE_NAME).exists():
            sys.exit(f"error: {src / LICENSE_NAME} would be replaced by the code license")
        shutil.copyfile(CODE_LICENSE_FILE, dst / LICENSE_NAME)
        _generate_dir_indexes(dst, [name], 1)
        print(f"copied {src.name}/ -> {dst}/")


def build_source_archive():
    """Write exercises/ and projects/ to one zip. Entries are sorted and carry a
    fixed timestamp, so unchanged sources give an identical file."""
    out = BOOK_OUT / ARCHIVE_NAME
    files = []
    for name in SOURCE_DIRS:
        for path in sorted((SRC / name).rglob("*")):
            rel = path.relative_to(SRC)
            ignored = any(fnmatch.fnmatch(part, pat)
                          for part in rel.parts for pat in _IGNORE_PATTERNS)
            if path.is_file() and not ignored:
                files.append((rel.as_posix(), path))
        if (SRC / name).exists():
            files.append((f"{name}/{LICENSE_NAME}", CODE_LICENSE_FILE))
    files.sort()
    if not files:
        out.unlink(missing_ok=True)
        return
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as archive:
        for arcname, path in files:
            info = zipfile.ZipInfo(arcname, date_time=(1980, 1, 1, 0, 0, 0))
            info.compress_type = zipfile.ZIP_DEFLATED
            info.external_attr = 0o644 << 16
            archive.writestr(info, path.read_bytes())
    print(f"wrote {out} ({len(files)} files)")


def copy_assets():
    if ASSETS_OUT.exists():
        shutil.rmtree(ASSETS_OUT)
    ASSETS_OUT.mkdir(parents=True)
    shutil.copy2(FORMATS / "html" / "style.css", ASSETS_OUT / "style.css")
    shutil.copy2(FORMATS / "pdf" / "print.css", ASSETS_OUT / "print.css")
    shutil.copy2(READER_JS, ASSETS_OUT / "reader.js")
    shutil.copy2(ROOT / "site" / "book.htaccess", BOOK_OUT / ".htaccess")


# ---------------------------------------------------------------------------
# PDF build: concatenate every chapter into one print.html (styled by
# style.css + print.css) and let headless Chrome paginate it. This reuses
# the exact same pandoc-generated HTML as the web book, so the PDF keeps the
# inline-SVG flowcharts, syntax highlighting and callout boxes that a
# pandoc->LaTeX route would drop on a machine without an SVG converter.
# ---------------------------------------------------------------------------

# Ghostscript EndPage hook that stamps a centred page number near the bottom
# of every page. Chrome's --print-to-pdf cannot run a custom footer template
# (that needs the DevTools protocol) and Blink ignores CSS @page margin-box
# counters, so the numbers are added in a second pass with gs. The x centre
# (297.6 pt) is half of A4 width, matching the `size: A4` in print.css.
PAGENUM_PS = """\
<<
  /EndPage {
    0 eq {
      gsave
      /Helvetica findfont 9 scalefont setfont
      0.45 setgray
      1 add 4 string cvs
      dup stringwidth pop 2 div 297.6 exch sub
      24 moveto show
      grestore
      true
    } { pop false } ifelse
  } bind
>> setpagedevice
"""


def stamp_page_numbers(pdf_path):
    """Add centred page numbers to an existing PDF in place using Ghostscript.
    Returns True on success; if gs is missing or fails, leaves the PDF
    untouched and returns False so the caller can warn."""
    gs = shutil.which("gs")
    if not gs:
        return False
    ps_path = pdf_path.with_suffix(".pagenum.ps")
    tmp_pdf = pdf_path.with_suffix(".numbered.pdf")
    ps_path.write_text(PAGENUM_PS, encoding="utf-8")
    try:
        result = subprocess.run(
            [gs, "-q", "-dBATCH", "-dNOPAUSE", "-dSAFER", "-sDEVICE=pdfwrite",
             f"-sOutputFile={tmp_pdf}", str(ps_path), str(pdf_path)],
            capture_output=True, text=True)
        if result.returncode != 0 or not tmp_pdf.exists():
            print("warning: gs failed to stamp page numbers:", file=sys.stderr)
            print(result.stderr, file=sys.stderr)
            tmp_pdf.unlink(missing_ok=True)
            return False
        tmp_pdf.replace(pdf_path)
        return True
    finally:
        ps_path.unlink(missing_ok=True)


def find_chrome():
    for name in CHROME_CANDIDATES:
        path = shutil.which(name)
        if path:
            return path
    return None


def anchor_for(href):
    """Stable in-document anchor id for a chapter's combined-page section."""
    return "ch-" + re.sub(r"[^a-z0-9]+", "-", md_to_html_name(href)[:-5].lower()).strip("-")


def render_print_toc(sections, lang):
    lines = ['<nav class="print-toc"><h2>' + escape_text(STRINGS[lang]["contents"]) + '</h2><ul>']
    for section in sections:
        if section["title"]:
            lines.append(f'<li class="toc-part">{escape_text(section["title"])}</li>')
        for item in section["items"]:
            if is_solution(item["href"]):
                continue
            lines.append(
                f'<li class="toc-chapter"><a href="#{anchor_for(item["href"])}">'
                f'{escape_text(item["title"])}</a></li>')
    lines.append("</ul></nav>")
    return "\n".join(lines)


# Only real <a> tags: code samples can contain href="..." with unescaped quotes.
_RELATIVE_HREF = re.compile(r'(<a\b[^>]*?\bhref=")(?![a-zA-Z][a-zA-Z0-9+.-]*:|#)([^"]+)"')


def absolute_links(body_html, lang):
    """print.html also feeds the PDF, where a relative link would turn into a
    file:// URL on the build machine. Links there point at the live site."""
    base = book_url(f"{lang}/")
    return _RELATIVE_HREF.sub(lambda m: f'{m.group(1)}{urljoin(base, m.group(2))}"', body_html)


def build_print_html(sections, flat, version, lang_src, lang_out, lang):
    """Write {lang_out}/print.html: cover page, table of contents, and every
    page in summary.md order, each chapter as its own section."""
    today = datetime.date.today().isoformat()
    print_html = lang_out / "print.html"
    chapters = []
    skipped = []
    for title, href in flat:
        md_path = lang_src / href
        if not md_path.exists():
            skipped.append(href)
            continue
        body_html = absolute_links(pandoc_body(md_path), lang)
        chapters.append(
            f'<section class="chapter" id="{anchor_for(href)}">\n{body_html}\n</section>')

    cover = (
        '<header class="cover">'
        f'<h1>{escape_text(BOOK_TITLE)}</h1>'
        f'<p class="subtitle">{escape_text(BOOK_SUBTITLE[lang])}</p>'
        f'<p class="meta">{escape_text(STRINGS[lang]["version"])} {escape_text(version)} &middot; {today}</p>'
        f'<p class="meta">{license_html(lang)}</p>'
        '</header>')

    doc = (
        f'<!DOCTYPE html>\n<html lang="{lang}">\n<head>\n'
        '<meta charset="utf-8">\n'
        f'<title>{escape_text(BOOK_TITLE)}</title>\n'
        f'<link rel="stylesheet" href="../assets/style.css?v={CSS_VERSION}">\n'
        f'<link rel="stylesheet" href="../assets/print.css?v={PRINT_CSS_VERSION}">\n'
        '</head>\n<body>\n<div class="print-doc">\n'
        + cover + "\n"
        + render_print_toc(sections, lang) + "\n"
        + "\n".join(chapters)
        + "\n</div>\n</body>\n</html>\n")

    print_html.write_text(doc, encoding="utf-8")
    return len(chapters), skipped, print_html


def build_pdf(sections, flat, version, lang_src, lang_out, lang):
    chrome = find_chrome()
    if not chrome:
        print("error: no Chrome/Chromium binary found on PATH; cannot build PDF",
              file=sys.stderr)
        print(f"  looked for: {', '.join(CHROME_CANDIDATES)}", file=sys.stderr)
        sys.exit(1)

    n_chapters, skipped, print_html = build_print_html(
        sections, flat, version, lang_src, lang_out, lang)
    print(f"[{lang}] wrote {print_html} ({n_chapters} chapters)")

    PDF_DIR.mkdir(parents=True, exist_ok=True)
    pdf_out = PDF_DIR / f"{PDF_BASENAME}-{lang}.pdf"
    cmd = [
        chrome,
        "--headless",
        "--no-sandbox",
        "--disable-gpu",
        "--no-pdf-header-footer",
        f"--print-to-pdf={pdf_out}",
        print_html.resolve().as_uri(),
    ]
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode != 0 or not pdf_out.exists():
        print(f"[{lang}] error: Chrome failed to produce the PDF", file=sys.stderr)
        print(result.stderr, file=sys.stderr)
        sys.exit(1)

    if stamp_page_numbers(pdf_out):
        print(f"[{lang}] built {pdf_out} (with page numbers)")
    else:
        print(f"[{lang}] built {pdf_out} (no page numbers: gs unavailable or failed)")
    if skipped:
        print(f"[{lang}] skipped {len(skipped)} placeholder pages listed in summary.md")


def add_release_line(body_html, lang):
    """Puts the version and release date under the first heading of a
    language's index page."""
    meta = release_html(VERSION, RELEASE_DATE, STRINGS[lang])
    if not meta:
        return body_html
    line = f'<p class="book-meta">{meta}</p>'
    head_end = body_html.find("</h1>")
    if head_end < 0:
        return line + "\n" + body_html
    head_end += len("</h1>")
    return body_html[:head_end] + "\n" + line + body_html[head_end:]


def build_root_index():
    lines = [
        '<!DOCTYPE html>',
        f'<html lang="{SUPPORTED_LANGS[0]}">',
        '<head>',
        '<meta charset="utf-8">',
        '<meta name="viewport" content="width=device-width, initial-scale=1">',
        f'<title>{escape_text(BOOK_TITLE)}</title>',
        *render_picker_seo_head(),
        f'<link rel="stylesheet" href="assets/style.css?v={CSS_VERSION}">',
        '</head>',
        '<body>',
        '<div class="lang-landing">',
        f'<h1>{escape_text(BOOK_TITLE)}</h1>',
        f'<p class="book-subtitle">{escape_text(BOOK_SUBTITLE[SUPPORTED_LANGS[0]])}</p>',
    ]
    meta = release_html(VERSION, RELEASE_DATE, STRINGS[SUPPORTED_LANGS[0]])
    if meta:
        lines.append(f'<p class="book-meta">{meta}</p>')
    lines += [
        '<ul>',
    ]
    for lang in SUPPORTED_LANGS:
        lines.append(f'<li><a href="{lang}/index.html">{LANG_NAMES[lang]}</a></li>')
    lines.append('</ul>')
    extras = [(n, n.capitalize()) for n in SOURCE_DIRS if (SRC / n).exists()]
    if extras:
        lines.append('<ul class="dir-extras">')
        for name, label in extras:
            lines.append(f'<li><a href="{name}/">{label}</a></li>')
        lines.append(f'<li><a href="{ARCHIVE_NAME}">{ARCHIVE_NAME}</a></li>')
        lines.append('</ul>')
    all_books = STRINGS[SUPPORTED_LANGS[0]]["all_books"]
    lines.append(f'<p class="home-link"><a href="../index.html">{escape_text(all_books)}</a></p>')
    lines += ['</div>', '</body>', '</html>']
    out = BOOK_OUT / "index.html"
    out.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"wrote {out}")


def build_lang(lang, template, make_pdf=False):
    lang_src = SRC / lang
    lang_out = BOOK_OUT / lang
    summary_file = lang_src / "summary.md"

    if not summary_file.exists():
        print(f"warning: no summary.md for lang '{lang}', skipping", file=sys.stderr)
        return

    # print.html is only written by --pdf, so a plain build must not lose it.
    kept_print = None
    if lang_out.exists():
        if not make_pdf and (lang_out / "print.html").exists():
            kept_print = (lang_out / "print.html").read_bytes()
        shutil.rmtree(lang_out)
    lang_out.mkdir()
    if kept_print is not None:
        (lang_out / "print.html").write_bytes(kept_print)

    summary_text = summary_file.read_text(encoding="utf-8")
    sections, flat = parse_summary(summary_text)

    built = 0
    stubs = 0
    for idx, (title, href) in enumerate(flat):
        md_path = lang_src / href
        if md_path.exists():
            md_text = md_path.read_text(encoding="utf-8")
            page_title = extract_title(md_text) or title
            body_html = pandoc_body(md_path)
            if href == "index.md":
                body_html = add_release_line(body_html, lang)
        else:
            page_title = title
            body_html = render_stub_body(lang, title, href)
            stubs += 1
        sidebar_html = render_sidebar(sections, highlight_href_for(href))
        prev_html, next_html = render_pager(flat, idx)
        lang_switcher_html = render_lang_switcher(lang, href)
        if md_path.exists():
            seo_html = render_seo_head(lang, href, page_title,
                                       page_description(body_html, lang, href, page_title))
        else:
            seo_html = "  " + ROBOTS_NOINDEX
        page = render_page(template, page_title, sidebar_html, body_html,
                           prev_html, next_html, lang, lang_switcher_html, seo_html,
                           reader_config(lang, href, page_title))
        out_path = lang_out / md_to_html_name(href)
        out_path.write_text(page, encoding="utf-8")
        if md_path.exists():
            (lang_out / href).write_text(markdown_copy(md_text, lang_src), encoding="utf-8")
        built += 1

    print(f"[{lang}] built {built} pages into {lang_out}/")
    if stubs:
        print(f"[{lang}] {stubs} pages are stubs (source .md not found)")

    if make_pdf:
        version = VERSION_FILE.read_text(encoding="utf-8").strip()
        build_pdf(sections, flat, version, lang_src, lang_out, lang)


def main(make_pdf=False, langs=None):
    if langs is None:
        langs = SUPPORTED_LANGS

    if not shutil.which("pandoc"):
        print("error: pandoc not found on PATH", file=sys.stderr)
        sys.exit(1)

    BOOK_OUT.mkdir(parents=True, exist_ok=True)
    copy_assets()
    copy_source_dirs()
    build_source_archive()

    template = TEMPLATE.read_text(encoding="utf-8")

    for lang in langs:
        build_lang(lang, template, make_pdf)

    build_root_index()


if __name__ == "__main__":
    main(make_pdf=bool(PDF_DIR), langs=[_args.lang] if _args.lang else None)
