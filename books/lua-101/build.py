#!/usr/bin/env python3
"""
Builds the static HTML book from book-src/ into book/ using pandoc.

Pandoc is used only to convert each chapter's Markdown body to HTML.
The surrounding page shell (sidebar, prev/next, head, etc.) is written
in Python directly from book-src/template.html, which keeps raw HTML
out of pandoc variables (pandoc HTML-escapes template variables).

Run from the repo root:
    python3 build.py
"""

import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SRC = ROOT / "book-src"
OUT = ROOT / "book"
SUMMARY = SRC / "SUMMARY.md"
TEMPLATE = SRC / "template.html"
ASSETS_SRC = SRC / "assets"
ASSETS_OUT = OUT / "assets"


def parse_summary(text):
    """
    Parses SUMMARY.md into:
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


def pandoc_body(md_path):
    """Convert a single markdown file to an HTML body fragment."""
    cmd = [
        "pandoc",
        "--from", "gfm+definition_lists+fenced_divs",
        "--to", "html5",
        "--highlight-style", "tango",
        str(md_path),
    ]
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode != 0:
        print(f"pandoc failed for {md_path}:", file=sys.stderr)
        print(result.stderr, file=sys.stderr)
        sys.exit(1)
    return result.stdout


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


def render_page(template, title, sidebar_html, body_html, prev_html, next_html):
    page = template
    page = page.replace("$title$", escape_text(title))
    page = page.replace("$root$", "")
    page = page.replace("$sidebar$", sidebar_html)
    page = page.replace("$body$", body_html)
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


def copy_assets():
    if ASSETS_OUT.exists():
        shutil.rmtree(ASSETS_OUT)
    shutil.copytree(ASSETS_SRC, ASSETS_OUT)


def main():
    if not shutil.which("pandoc"):
        print("error: pandoc not found on PATH", file=sys.stderr)
        sys.exit(1)

    OUT.mkdir(exist_ok=True)
    copy_assets()

    template = TEMPLATE.read_text(encoding="utf-8")
    summary_text = SUMMARY.read_text(encoding="utf-8")
    sections, flat = parse_summary(summary_text)

    built = 0
    skipped = []
    for idx, (title, href) in enumerate(flat):
        md_path = SRC / href
        if not md_path.exists():
            skipped.append(href)
            continue
        md_text = md_path.read_text(encoding="utf-8")
        page_title = extract_title(md_text) or title
        body_html = pandoc_body(md_path)
        sidebar_html = render_sidebar(sections, highlight_href_for(href))
        prev_html, next_html = render_pager(flat, idx)
        page = render_page(template, page_title, sidebar_html, body_html, prev_html, next_html)
        out_path = OUT / md_to_html_name(href)
        out_path.write_text(page, encoding="utf-8")
        built += 1

    print(f"built {built} pages into {OUT}/")
    if skipped:
        print(f"skipped {len(skipped)} placeholder pages listed in SUMMARY:")
        for s in skipped:
            print(f"  - {s}")


if __name__ == "__main__":
    main()
