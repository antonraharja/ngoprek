#!/usr/bin/env python3
"""
Generates web/index.html from site/landing.html, with one link per book in
books/, sorted by title. Books not yet built into web/ are left out with a
warning, so the page never links to a missing directory.
"""

import html
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BOOKS = ROOT / "books"
WEB = ROOT / "web"
TEMPLATE = ROOT / "site" / "landing.html"


def main():
    books = []
    for config in BOOKS.glob("*/book.json"):
        name = config.parent.name
        if not (WEB / name / "index.html").is_file():
            print(f"warning: {name} is not built, leaving it off the landing page",
                  file=sys.stderr)
            continue
        title = json.loads(config.read_text(encoding="utf-8"))["title"]
        books.append((title, name))
    if not books:
        sys.exit("error: no built books for the landing page")

    links = "\n".join(
        f'<p><a href="{name}/">{html.escape(title)}</a></p>'
        for title, name in sorted(books))
    page = TEMPLATE.read_text(encoding="utf-8").replace("$books$", links)
    (WEB / "index.html").write_text(page, encoding="utf-8")
    print(f"wrote {WEB / 'index.html'} ({len(books)} books)")


if __name__ == "__main__":
    main()
