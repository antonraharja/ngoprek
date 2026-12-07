#!/usr/bin/env python3
"""
Generates from site/site.json and books/:
  web/index.html          from site/landing.html, one link per book, sorted by title
  web/sitemap.html        from site/sitemap-page.html, every book, language and page,
                          in summary.md order
  web/sitemap.xml         sitemap index pointing to the two sitemaps below
  web/sitemap-site.xml    the landing page and web/sitemap.html
  web/<book>/sitemap.xml  the book page and its indexable language pages
  web/robots.txt          points to the sitemap index

Books not yet built into web/ are left out with a warning, so the output never
links to a missing directory. Pages marked noindex are left out of the sitemaps.
"""

import re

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
SITEMAP_TEMPLATE = ROOT / "site" / "sitemap-page.html"
SITE = json.loads((ROOT / "site" / "site.json").read_text(encoding="utf-8"))
BASE_URL = SITE["base_url"].rstrip("/")
NOINDEX_MARK = '<meta name="robots" content="noindex'
SITEMAP_NS = "http://www.sitemaps.org/schemas/sitemap/0.9"


def landing_subtitle(config):
    """The page is in English; use the book's first language if it has no English."""
    subtitle = config["subtitle"]
    return subtitle.get("en") or subtitle[config["languages"][0]]


def seo_head(title, path, ld_type):
    name, description, author = SITE["site_name"], SITE["description"], SITE["author"]
    url = f"{BASE_URL}/{path}"
    image_bytes = (ROOT / "site" / SITE["share_image"]).read_bytes()
    image_url = (f"{BASE_URL}/{SITE['share_image']}"
                 f"?v={hashlib.sha256(image_bytes).hexdigest()[:10]}")
    data = {"@context": "https://schema.org", "@type": ld_type, "name": title,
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
        f'<meta property="og:title" content="{html.escape(title)}">',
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
        for title, name, subtitle, _ in sorted(books, key=lambda b: b[:3]))
    page = TEMPLATE.read_text(encoding="utf-8")
    page = page.replace("$seo_head$", seo_head(SITE["site_name"], "", "WebSite"))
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


def indexable_pages(book, lang):
    """Built pages of one language that search engines may index, by file name."""
    names = set()
    for page in (WEB / book / lang).glob("*.html"):
        if page.name == "print.html":
            continue
        if NOINDEX_MARK in page.read_text(encoding="utf-8"):
            continue
        names.add(page.name)
    return names


def write_urlset(path, urls):
    lines = ['<?xml version="1.0" encoding="UTF-8"?>', f'<urlset xmlns="{SITEMAP_NS}">']
    for url, lastmod in urls:
        date = f"<lastmod>{lastmod}</lastmod>" if lastmod else ""
        lines.append(f"  <url><loc>{escape(url)}</loc>{date}</url>")
    lines.append("</urlset>")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"wrote {path} ({len(urls)} URLs)")


def write_sitemaps(books):
    """Writes one sitemap per book under its own directory, a sitemap for the
    root pages, and web/sitemap.xml as the index of all of them. A book's
    sitemap only lists URLs under its directory, as the protocol requires."""
    entries = []
    write_urlset(WEB / "sitemap-site.xml",
                 [(f"{BASE_URL}/", None), (f"{BASE_URL}/sitemap.html", None)])
    entries.append((f"{BASE_URL}/sitemap-site.xml", None))
    for _, name, _, config in sorted(books, key=lambda b: b[1]):
        urls = [(f"{BASE_URL}/{name}/", None)]
        dates = last_commit_dates(name)
        for lang in config["languages"]:
            for page in sorted(indexable_pages(name, lang)):
                source = f"books/{name}/{lang}/{page[:-len('.html')]}.md"
                urls.append((f"{BASE_URL}/{name}/{lang}/{page}", dates.get(source)))
        write_urlset(WEB / name / "sitemap.xml", urls)
        known = [d for _, d in urls if d]
        entries.append((f"{BASE_URL}/{name}/sitemap.xml", max(known) if known else None))
    lines = ['<?xml version="1.0" encoding="UTF-8"?>', f'<sitemapindex xmlns="{SITEMAP_NS}">']
    for url, lastmod in entries:
        date = f"<lastmod>{lastmod}</lastmod>" if lastmod else ""
        lines.append(f"  <sitemap><loc>{escape(url)}</loc>{date}</sitemap>")
    lines.append("</sitemapindex>")
    (WEB / "sitemap.xml").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"wrote {WEB / 'sitemap.xml'} ({len(entries)} sitemaps)")


_SUMMARY_H2 = re.compile(r"^##\s+(.+?)\s*$")
_SUMMARY_LINK = re.compile(r"^(\s*)(?:-\s+)?\[([^\]]+)\]\(([^)]+)\)\s*$")


def summary_outline(text):
    """Reads summary.md as [(section title or None, [(depth, title, href), ...]), ...]."""
    sections = [(None, [])]
    for line in text.splitlines():
        line = line.rstrip()
        m = _SUMMARY_H2.match(line)
        if m:
            sections.append((m.group(1), []))
            continue
        m = _SUMMARY_LINK.match(line)
        if m:
            depth = len(m.group(1).expandtabs(4)) // 4
            sections[-1][1].append((depth, m.group(2), m.group(3)))
    return [(title, items) for title, items in sections if items]


def render_page_list(items, lang, pages):
    """Nested <ul> of the built, indexable pages in items, keeping summary depth."""
    out, depth = [], -1
    for level, title, href in items:
        name = href[:-3] + ".html" if href.endswith(".md") else href
        if name not in pages:
            continue
        level = min(level, depth + 1)
        if level > depth:
            out.append("<ul>" * (level - depth))
        elif level < depth:
            out.append("</li>" + "</ul></li>" * (depth - level))
        else:
            out.append("</li>")
        depth = level
        out.append(f'<li><a href="{html.escape(lang)}/{html.escape(name)}">'
                   f'{html.escape(title)}</a>')
    if depth >= 0:
        out.append("</li>" + "</ul></li>" * depth + "</ul>")
    return "".join(out)


def write_sitemap_page(books):
    parts = []
    for title, name, subtitle, config in sorted(books, key=lambda b: b[:3]):
        parts.append(f'<section id="{html.escape(name)}">'
                     f'<h2><a href="{html.escape(name)}/">{html.escape(title)}</a></h2>'
                     f'<p class="subtitle">{html.escape(subtitle)}</p>')
        for lang in config["languages"]:
            summary = BOOKS / name / lang / "summary.md"
            if not summary.is_file():
                print(f"warning: no {summary}, leaving it off the sitemap page",
                      file=sys.stderr)
                continue
            pages = indexable_pages(name, lang)
            book_prefix = f"{html.escape(name)}/"
            body = []
            for section, items in summary_outline(summary.read_text(encoding="utf-8")):
                listing = render_page_list(items, lang, pages)
                if not listing:
                    continue
                if section:
                    body.append(f"<h4>{html.escape(section)}</h4>")
                body.append(listing.replace('<a href="', f'<a href="{book_prefix}'))
            if not body:
                continue
            lang_name = config["lang_names"][lang]
            parts.append(f'<div lang="{html.escape(lang)}">'
                         f'<h3><a href="{book_prefix}{html.escape(lang)}/">'
                         f'{html.escape(lang_name)}</a></h3>{"".join(body)}</div>')
        parts.append("</section>")
    title = f"Sitemap - {SITE['site_name']}"
    page = SITEMAP_TEMPLATE.read_text(encoding="utf-8")
    page = page.replace("$seo_head$", seo_head(title, "sitemap.html", "WebPage"))
    page = page.replace("$title$", html.escape(title))
    page = page.replace("$site_name$", html.escape(SITE["site_name"]))
    page = page.replace("$books$", "\n".join(parts))
    (WEB / "sitemap.html").write_text(page, encoding="utf-8")
    print(f"wrote {WEB / 'sitemap.html'} ({len(books)} books)")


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
        books.append((config["title"], name, landing_subtitle(config), config))
    if not books:
        sys.exit("error: no built books for the landing page")

    write_landing(books)
    write_sitemap_page(books)
    write_sitemaps(books)
    write_robots()


if __name__ == "__main__":
    main()
