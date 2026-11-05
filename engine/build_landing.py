#!/usr/bin/env python3
"""
Generates from site/site.json and books/:
  web/index.html   from site/landing.html, one link per book, sorted by title
  web/sitemap.xml  the landing page, book pages and chapter pages
  web/robots.txt   points to the sitemap

Books not yet built into web/ are left out with a warning, so the output never
links to a missing directory. Pages marked noindex are left out of the sitemap.
"""

import hashlib
import html
import json
import subprocess
import sys
from pathlib import Path
from xml.sax.saxutils import escape

ROOT = Path(__file__).resolve().parent.parent
BOOKS = ROOT / "books"
WEB = ROOT / "web"
TEMPLATE = ROOT / "site" / "landing.html"
SITE = json.loads((ROOT / "site" / "site.json").read_text(encoding="utf-8"))
BASE_URL = SITE["base_url"].rstrip("/")
NOINDEX_MARK = '<meta name="robots" content="noindex'


def landing_subtitle(config):
    """The page is in English; use the book's first language if it has no English."""
    subtitle = config["subtitle"]
    return subtitle.get("en") or subtitle[config["languages"][0]]


def seo_head():
    name, description, author = SITE["site_name"], SITE["description"], SITE["author"]
    url = f"{BASE_URL}/"
    image_bytes = (ROOT / "site" / SITE["share_image"]).read_bytes()
    image_url = (f"{BASE_URL}/{SITE['share_image']}"
                 f"?v={hashlib.sha256(image_bytes).hexdigest()[:10]}")
    data = {"@context": "https://schema.org", "@type": "WebSite", "name": name,
            "url": url, "description": description,
            "author": {"@type": "Person", "name": author}}
    ld = json.dumps(data, ensure_ascii=False).replace("</", "<\\/")
    return "\n".join([
        f'<meta name="description" content="{html.escape(description)}">',
        f'<meta name="author" content="{html.escape(author)}">',
        '<link rel="icon" href="/favicon.ico" sizes="48x48">',
        '<link rel="icon" href="/favicon.svg" type="image/svg+xml">',
        '<link rel="apple-touch-icon" href="/apple-touch-icon.png">',
        f'<link rel="canonical" href="{html.escape(url)}">',
        f'<meta property="og:site_name" content="{html.escape(name)}">',
        '<meta property="og:type" content="website">',
        f'<meta property="og:title" content="{html.escape(name)}">',
        f'<meta property="og:description" content="{html.escape(description)}">',
        f'<meta property="og:url" content="{html.escape(url)}">',
        f'<meta property="og:image" content="{html.escape(image_url)}">',
        '<meta property="og:image:width" content="1200">',
        '<meta property="og:image:height" content="630">',
        f'<meta property="og:image:alt" content="{html.escape(SITE["share_image_alt"])}">',
        '<meta name="twitter:card" content="summary_large_image">',
        f'<script type="application/ld+json">{ld}</script>',
    ])


def write_landing(books):
    links = "\n".join(
        f'<div class="book"><a href="{name}/">{html.escape(title)}</a>'
        f'<span>{html.escape(subtitle)}</span></div>'
        for title, name, subtitle, _ in sorted(books))
    page = TEMPLATE.read_text(encoding="utf-8")
    page = page.replace("$seo_head$", seo_head())
    page = page.replace("$site_name$", html.escape(SITE["site_name"]))
    page = page.replace("$books$", links)
    (WEB / "index.html").write_text(page, encoding="utf-8")
    print(f"wrote {WEB / 'index.html'} ({len(books)} books)")


def last_commit_dates(book):
    """Maps a path under books/ to the date of its last commit. Empty without git."""
    try:
        out = subprocess.run(
            ["git", "-C", str(ROOT), "log", "--format=%x00%cs", "--name-only", "--",
             f"books/{book}"],
            capture_output=True, text=True, check=True).stdout
    except (OSError, subprocess.CalledProcessError) as err:
        print(f"warning: no lastmod for {book} in the sitemap: {err}", file=sys.stderr)
        return {}
    dates, current = {}, None
    for line in out.splitlines():
        if line.startswith("\0"):
            current = line[1:]
        elif line:
            dates.setdefault(line, current)
    return dates


def write_sitemap(books):
    urls = [(f"{BASE_URL}/", None)]
    for _, name, _, languages in sorted(books, key=lambda b: b[1]):
        urls.append((f"{BASE_URL}/{name}/", None))
        dates = last_commit_dates(name)
        for lang in languages:
            for page in sorted((WEB / name / lang).glob("*.html")):
                if page.name == "print.html":
                    continue
                if NOINDEX_MARK in page.read_text(encoding="utf-8"):
                    continue
                source = f"books/{name}/{lang}/{page.stem}.md"
                urls.append((f"{BASE_URL}/{name}/{lang}/{page.name}", dates.get(source)))
    lines = ['<?xml version="1.0" encoding="UTF-8"?>',
             '<urlset xmlns="http://www.sitemaps.org/schemas/sitemap/0.9">']
    for url, lastmod in urls:
        date = f"<lastmod>{lastmod}</lastmod>" if lastmod else ""
        lines.append(f"  <url><loc>{escape(url)}</loc>{date}</url>")
    lines.append("</urlset>")
    (WEB / "sitemap.xml").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"wrote {WEB / 'sitemap.xml'} ({len(urls)} URLs)")


def write_robots():
    text = f"User-agent: *\nAllow: /\n\nSitemap: {BASE_URL}/sitemap.xml\n"
    (WEB / "robots.txt").write_text(text, encoding="utf-8")
    print(f"wrote {WEB / 'robots.txt'}")


def main():
    books = []
    for config_path in BOOKS.glob("*/book.json"):
        name = config_path.parent.name
        if not (WEB / name / "index.html").is_file():
            print(f"warning: {name} is not built, leaving it off the landing page",
                  file=sys.stderr)
            continue
        config = json.loads(config_path.read_text(encoding="utf-8"))
        books.append((config["title"], name, landing_subtitle(config), config["languages"]))
    if not books:
        sys.exit("error: no built books for the landing page")

    write_landing(books)
    write_sitemap(books)
    write_robots()


if __name__ == "__main__":
    main()
