#!/usr/bin/env python3
"""
Generates from site/site.json and books/:
  web/index.html          from site/landing.html, one link per book, sorted by title
  web/sitemap.html        from site/sitemap-page.html, every book, language and page,
                          in summary.md order
  web/sitemap.xml         sitemap index pointing to the two sitemaps below
  web/sitemap-site.xml    the landing page and web/sitemap.html
  web/<book>/sitemap.xml  the book page and its indexable language pages
  web/robots.txt          points to the sitemap index, with the Content-Signal line
                          from site.json when set
  web/<page>.html         from site/page.html and site/pages/<page>.html, one per entry
                          in site.json "pages"; an empty fragment gives a noindex page
                          that is left out of the sitemap and llms.txt
  web/<lang>/             index.html, library.html and the pages above in each language of site.json
                          "translations", from site/pages/<lang>/<page>.html
  web/library.html        from site/library-page.html, the reader's bookmarks, notes,
                          highlights and read marks, kept in the browser by
                          assets/reader.js; noindex, left out of the sitemaps and llms.txt
  web/assets/reader.js    copy of formats/html/reader.js for the library page
  web/llms.txt            site summary and key links in llms.txt format
  web/index.md            the same text, served for "/" when Accept asks for text/markdown
  web/books.json          every book, language and indexable page; read by the WebMCP
                          tools on the landing page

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

from release import book_release, release_html

ROOT = Path(__file__).resolve().parent.parent
BOOKS = ROOT / "books"
WEB = ROOT / "web"
TEMPLATE = ROOT / "site" / "landing.html"
SITEMAP_TEMPLATE = ROOT / "site" / "sitemap-page.html"
PAGE_TEMPLATE = ROOT / "site" / "page.html"
PAGES_DIR = ROOT / "site" / "pages"
LIBRARY_TEMPLATE = ROOT / "site" / "library-page.html"
LIBRARY_PAGE = "library.html"
READER_JS = ROOT / "formats" / "html" / "reader.js"
SITE = json.loads((ROOT / "site" / "site.json").read_text(encoding="utf-8"))
STRINGS = json.loads((ROOT / "formats" / "strings.json").read_text(encoding="utf-8"))
BASE_URL = SITE["base_url"].rstrip("/")
# The site's own pages are in English at the root; translations go to <lang>/.
DEFAULT_LANG = "en"
SITE_LANGS = [DEFAULT_LANG, *SITE.get("translations", {})]
NOINDEX_MARK = '<meta name="robots" content="noindex'
SITEMAP_NS = "http://www.sitemaps.org/schemas/sitemap/0.9"


def site_text(key, lang):
    """A site.json value in one language. A missing translation stops the build."""
    if lang == DEFAULT_LANG:
        return SITE[key]
    try:
        return SITE["translations"][lang][key]
    except KeyError:
        sys.exit(f'error: site.json translations.{lang} has no "{key}"')


def lang_prefix(lang):
    return "" if lang == DEFAULT_LANG else f"{lang}/"


def landing_subtitle(config, lang=DEFAULT_LANG):
    """The subtitle in the page's language, else the book's first language."""
    subtitle = config["subtitle"]
    return subtitle.get(lang) or subtitle[config["languages"][0]]


def render_lang_switcher(current, path):
    """Links to the same page in the other site languages. path is the file
    name, empty for the homepage."""
    parts = []
    for lang in SITE_LANGS:
        name = html.escape(STRINGS[lang]["language_name"])
        if lang == current:
            parts.append(f"<strong>{name}</strong>")
        else:
            parts.append(f'<a href="/{lang_prefix(lang)}{html.escape(path)}" '
                         f'lang="{lang}" hreflang="{lang}">{name}</a>')
    return '<p class="lang-switcher">' + " / ".join(parts) + "</p>"


def site_organization():
    """Organization node for the homepage JSON-LD, from site.json "contact"
    (name, email, optional "same_as" list of the person's profile URLs) and the
    optional top-level "same_as" list of the site's own profile URLs."""
    contact = SITE["contact"]
    person = {"@type": "Person", "name": contact["name"]}
    org = {"@type": "Organization", "@id": f"{BASE_URL}/#org", "name": SITE["site_name"],
           "url": f"{BASE_URL}/", "logo": f"{BASE_URL}/apple-touch-icon.png",
           "description": SITE["description"], "founder": person}
    if contact.get("email"):
        person["email"] = contact["email"]
        org["email"] = contact["email"]
    if contact.get("same_as"):
        person["sameAs"] = contact["same_as"]
    if SITE.get("same_as"):
        org["sameAs"] = SITE["same_as"]
    return org


RELEASES = {}


def release_ld(name):
    """JSON-LD version and dateModified of a book, for those that are known."""
    version, date = RELEASES[name]
    return {k: v for k, v in (("version", version), ("dateModified", date)) if v}


def book_collection(books, lang):
    """CollectionPage node for the homepage JSON-LD: the listed books as an
    ItemList of Book nodes, in the order shown on the page."""
    author = {"@type": "Person", "name": SITE["author"]}
    items = []
    for i, (title, name, _, config) in enumerate(sorted(books, key=lambda b: b[:3]), 1):
        items.append({"@type": "ListItem", "position": i, "item": {
            "@type": "Book", "@id": f"{BASE_URL}/{name}/#book", "name": title,
            "url": f"{BASE_URL}/{name}/", "description": landing_subtitle(config, lang),
            "inLanguage": config["languages"], "bookFormat": "https://schema.org/EBook",
            "isAccessibleForFree": True, "author": author,
            "publisher": {"@id": f"{BASE_URL}/#org"},
            "license": SITE["license"]["content"]["url"],
            **release_ld(name)}})
    url = f"{BASE_URL}/{lang_prefix(lang)}"
    return {"@type": "CollectionPage", "@id": f"{url}#page", "url": url,
            "name": SITE["site_name"], "description": site_text("description", lang),
            "inLanguage": lang,
            "isPartOf": {"@id": f"{BASE_URL}/#website"},
            "mainEntity": {"@type": "ItemList", "numberOfItems": len(items),
                           "itemListElement": items}}


def seo_head(title, path, ld_type, noindex=False, books=(), lang=DEFAULT_LANG,
             translated=False):
    """path is the file name without the language directory. translated adds
    hreflang links to the same page in every site language."""
    name, author = SITE["site_name"], SITE["author"]
    description = site_text("description", lang)
    url = f"{BASE_URL}/{lang_prefix(lang)}{path}"
    image_bytes = (ROOT / "site" / SITE["share_image"]).read_bytes()
    image_url = (f"{BASE_URL}/{SITE['share_image']}"
                 f"?v={hashlib.sha256(image_bytes).hexdigest()[:10]}")
    data = {"@context": "https://schema.org", "@type": ld_type, "name": title,
            "url": url, "description": description, "inLanguage": lang,
            "author": {"@type": "Person", "name": author},
            "license": SITE["license"]["content"]["url"]}
    if path == "" and SITE.get("contact"):
        data = {"@context": "https://schema.org", "@graph": [
            {**{k: v for k, v in data.items() if k != "@context"},
             "url": f"{BASE_URL}/", "description": SITE["description"],
             "inLanguage": SITE_LANGS, "@id": f"{BASE_URL}/#website", "publisher": {"@id": f"{BASE_URL}/#org"}},
            site_organization()] + ([book_collection(books, lang)] if books else [])}
    ld = json.dumps(data, ensure_ascii=False).replace("</", "<\\/")
    alternates = [(code, f"{BASE_URL}/{lang_prefix(code)}{path}") for code in SITE_LANGS]
    alternates.append(("x-default", f"{BASE_URL}/{path}"))
    return "\n".join(([] if not noindex else
                       ['<meta name="robots" content="noindex, follow">']) + [
        f'<meta name="description" content="{html.escape(description)}">',
        f'<meta name="author" content="{html.escape(author)}">',
        '<link rel="icon" href="/favicon.ico" sizes="48x48">',
        '<link rel="icon" href="/favicon.svg" type="image/svg+xml">',
        '<link rel="apple-touch-icon" href="/apple-touch-icon.png">',
        f'<link rel="canonical" href="{html.escape(url)}">',
        *([f'<link rel="alternate" hreflang="{code}" href="{html.escape(href)}">'
           for code, href in alternates] if translated else []),
        f'<meta property="og:locale" content="{STRINGS[lang]["og_locale"]}">',
        f'<meta property="og:site_name" content="{html.escape(name)}">',
        '<meta property="og:type" content="website">',
        f'<meta property="og:title" content="{html.escape(title)}">',
        f'<meta property="og:description" content="{html.escape(description)}">',
        f'<meta property="og:url" content="{html.escape(url)}">',
        f'<meta property="og:image" content="{html.escape(image_url)}">',
        '<meta property="og:image:width" content="1200">',
        '<meta property="og:image:height" content="630">',
        f'<meta property="og:image:alt" content="{html.escape(site_text("share_image_alt", lang))}">',
        '<meta name="twitter:card" content="summary_large_image">',
        f'<script type="application/ld+json">{ld}</script>',
    ])


def site_pages(lang=DEFAULT_LANG):
    """[(file name, title, body HTML)] from site.json "pages" and site/pages/,
    or from the language's "pages" and site/pages/<lang>/."""
    out = []
    titles = site_text("pages", lang) if SITE.get("pages") else {}
    for name in SITE.get("pages", {}):
        if name not in titles:
            sys.exit(f"error: site.json translations.{lang}.pages has no {name}")
        title = titles[name]
        path = PAGES_DIR / lang_prefix(lang) / name
        if not path.is_file():
            sys.exit(f"error: site.json lists page {name} but {path} does not exist")
        out.append((name, title, path.read_text(encoding="utf-8").strip()))
    return out


def write_site_pages(pages, lang):
    template = PAGE_TEMPLATE.read_text(encoding="utf-8")
    for name, title, body in pages:
        if not body:
            print(f"warning: {PAGES_DIR / lang_prefix(lang) / name} is empty, writing it as noindex",
                  file=sys.stderr)
        full_title = f"{title} - {SITE['site_name']}"
        page = template.replace("$seo_head$",
                                seo_head(full_title, name, "WebPage", noindex=not body,
                                         lang=lang, translated=True))
        page = page.replace("$lang$", lang)
        page = page.replace("$lang_switcher$", render_lang_switcher(lang, name))
        page = page.replace("$home$", f"/{lang_prefix(lang)}")
        page = page.replace("$title$", html.escape(full_title))
        page = page.replace("$site_name$", html.escape(SITE["site_name"]))
        page = page.replace("$heading$", html.escape(title))
        page = page.replace("$content$", body)
        out = WEB / lang_prefix(lang) / name
        out.write_text(page, encoding="utf-8")
        print(f"wrote {out}")


def write_reader_js():
    """web/assets/reader.js, with a content hash for its URL."""
    data = READER_JS.read_bytes()
    out = WEB / "assets" / "reader.js"
    out.parent.mkdir(exist_ok=True)
    out.write_bytes(data)
    print(f"wrote {out}")
    return f"/assets/reader.js?v={hashlib.sha256(data).hexdigest()[:10]}"


def write_library(lang, reader_js):
    """The library page: filled in the browser by reader.js from localStorage,
    so it is noindex and not listed in the sitemaps or llms.txt."""
    strings = STRINGS[lang].get("reader")
    if not strings:
        sys.exit(f'error: no "reader" strings in formats/strings.json for {lang}')
    title = strings["library"]
    full_title = f"{title} - {SITE['site_name']}"
    config = json.dumps({"strings": strings, "books": "/books.json"},
                        ensure_ascii=False).replace("</", "<\\/")
    page = LIBRARY_TEMPLATE.read_text(encoding="utf-8")
    page = page.replace("$seo_head$", seo_head(full_title, LIBRARY_PAGE, "WebPage", noindex=True,
                                               lang=lang, translated=True))
    page = page.replace("$reader_config$", config)
    page = page.replace("$reader_js$", html.escape(reader_js))
    page = page.replace("$noscript$", html.escape(strings["noscript"]))
    page = page.replace("$lang$", lang)
    page = page.replace("$lang_switcher$", render_lang_switcher(lang, LIBRARY_PAGE))
    page = page.replace("$home$", f"/{lang_prefix(lang)}")
    page = page.replace("$title$", html.escape(full_title))
    page = page.replace("$site_name$", html.escape(SITE["site_name"]))
    page = page.replace("$heading$", html.escape(title))
    out = WEB / lang_prefix(lang) / LIBRARY_PAGE
    out.write_text(page, encoding="utf-8")
    print(f"wrote {out}")


def license_html(lang):
    def link(lic):
        return (f'<a href="{html.escape(lic["url"])}" rel="license">'
                f'{html.escape(lic["name"])}</a>')
    lic = SITE["license"]
    return STRINGS[lang]["license"].format(content=link(lic["content"]),
                                           code=link(lic["code"]))


def write_landing(books, pages, lang):
    def book_href(name, config):
        # English links to the book's language picker, a translation straight
        # to the book in that language when it has one.
        if lang == DEFAULT_LANG:
            return f"{name}/"
        return f"/{name}/{lang}/" if lang in config["languages"] else f"/{name}/"

    def book_meta(name):
        meta = release_html(*RELEASES[name], STRINGS[lang])
        return f'<span class="book-meta">{meta}</span>' if meta else ""

    links = "\n".join(
        f'<div class="book"><a href="{book_href(name, config)}">{html.escape(title)}</a>'
        f'<span>{html.escape(landing_subtitle(config, lang))}</span>{book_meta(name)}</div>'
        for title, name, _, config in sorted(books, key=lambda b: b[:3]))
    page = TEMPLATE.read_text(encoding="utf-8")
    page = page.replace("$seo_head$", seo_head(SITE["site_name"], "", "WebSite", books=books,
                                                 lang=lang, translated=True))
    page = page.replace("$lang$", lang)
    page = page.replace("$lang_switcher$", render_lang_switcher(lang, ""))
    page = page.replace("$site_name$", html.escape(SITE["site_name"]))
    page = page.replace("$books$", links)
    footer = [f'<a href="{html.escape(n)}">{html.escape(t)}</a>' for n, t, _ in pages]
    footer.append(f'<a href="{LIBRARY_PAGE}">{html.escape(STRINGS[lang]["reader"]["library"])}</a>')
    sitemap = "Sitemap" if lang == DEFAULT_LANG else html.escape(site_text("sitemap", lang))
    footer.append(f'<a href="/sitemap.html">{sitemap}</a>')
    if SITE.get("repo_url"):
        footer.append(f'<a href="{html.escape(SITE["repo_url"])}">GitHub</a>')
    page = page.replace("$footer$", " &middot; ".join(footer))
    page = page.replace("$license$", license_html(lang))
    out = WEB / lang_prefix(lang) / "index.html"
    out.write_text(page, encoding="utf-8")
    print(f"wrote {out} ({len(books)} books)")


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


def write_sitemaps(books, pages_by_lang):
    """Writes one sitemap per book under its own directory, a sitemap for the
    root pages, and web/sitemap.xml as the index of all of them. A book's
    sitemap only lists URLs under its directory, as the protocol requires."""
    entries = []
    write_urlset(WEB / "sitemap-site.xml",
                 [(f"{BASE_URL}/", None), (f"{BASE_URL}/sitemap.html", None)]
                 + [(f"{BASE_URL}/{lang_prefix(lang)}", None) for lang in SITE_LANGS[1:]]
                 + [(f"{BASE_URL}/{lang_prefix(lang)}{n}", None)
                    for lang, pages in pages_by_lang.items() for n, _, body in pages if body])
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


def outline_pages(name, lang):
    """[(part, depth, title, file name)] of the built, indexable pages of one
    language, in summary.md order. Empty when summary.md is missing."""
    summary = BOOKS / name / lang / "summary.md"
    if not summary.is_file():
        return []
    pages = indexable_pages(name, lang)
    out = []
    for section, items in summary_outline(summary.read_text(encoding="utf-8")):
        for depth, title, href in items:
            page = href[:-3] + ".html" if href.endswith(".md") else href
            if page in pages:
                out.append((section, depth, title, page))
    return out


def page_entry(name, lang, part, depth, title, page):
    """One page in books.json; "markdown" is set when the .md copy was built."""
    entry = {"title": title, "url": f"{BASE_URL}/{name}/{lang}/{page}",
             "part": part, "depth": depth}
    md = page[:-len(".html")] + ".md"
    if (WEB / name / lang / md).is_file():
        entry["markdown"] = f"{BASE_URL}/{name}/{lang}/{md}"
    return entry


def write_books_json(books):
    data = {"site": SITE["site_name"], "url": f"{BASE_URL}/", "books": []}
    for title, name, subtitle, config in sorted(books, key=lambda b: b[:3]):
        langs = []
        for lang in config["languages"]:
            langs.append({
                "code": lang, "name": config["lang_names"][lang],
                "url": f"{BASE_URL}/{name}/{lang}/",
                "pages": [page_entry(name, lang, part, depth, t, p)
                          for part, depth, t, p in outline_pages(name, lang)]})
        data["books"].append({"id": name, "title": title, "subtitle": subtitle,
                              "url": f"{BASE_URL}/{name}/", "languages": langs})
    (WEB / "books.json").write_text(json.dumps(data, ensure_ascii=False, indent=1) + "\n",
                                    encoding="utf-8")
    print(f"wrote {WEB / 'books.json'}")


def write_llms(books, pages):
    """web/llms.txt and web/index.md share the same Markdown text."""
    lines = [f"# {SITE['site_name']}", "", f"> {SITE['description']}", "", "## Books", ""]
    for title, name, subtitle, config in sorted(books, key=lambda b: b[:3]):
        langs = ", ".join(f"[{config['lang_names'][lang]}]({BASE_URL}/{name}/{lang}/)"
                          for lang in config["languages"])
        lines.append(f"- [{title}]({BASE_URL}/{name}/): {subtitle.rstrip('.')}. Languages: {langs}")
    lines += ["", "Every book page has a Markdown copy at the same path with .md in place "
              "of .html, also served for the .html URL when Accept includes text/markdown.",
              "", "## Site", ""]
    lines += [f"- [{t}]({BASE_URL}/{n})" for n, t, body in pages if body]
    lines += [f"- [Sitemap]({BASE_URL}/sitemap.html): every book, language and page",
              f"- [Sitemap XML]({BASE_URL}/sitemap.xml)",
              f"- [Book index JSON]({BASE_URL}/books.json): books, languages and pages"]
    lic = SITE["license"]
    lines += ["", "## License", "",
              f"- Text: [{lic['content']['name']}]({lic['content']['url']})",
              f"- Code in exercises and projects: [{lic['code']['name']}]({lic['code']['url']})"]
    text = "\n".join(lines) + "\n"
    for path in (WEB / "llms.txt", WEB / "index.md"):
        path.write_text(text, encoding="utf-8")
        print(f"wrote {path}")


def write_robots():
    signal = SITE.get("content_signal")
    group = f"User-agent: *\nContent-Signal: {signal}\n" if signal else "User-agent: *\n"
    text = f"{group}Allow: /\n\nSitemap: {BASE_URL}/sitemap.xml\n"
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
        RELEASES[name] = book_release(config_path.parent)
    if not books:
        sys.exit("error: no built books for the landing page")

    for lang in SITE_LANGS:
        if lang not in STRINGS:
            sys.exit(f"error: no entry for {lang} in formats/strings.json")
    pages_by_lang = {lang: site_pages(lang) for lang in SITE_LANGS}
    reader_js = write_reader_js()
    for lang, lang_pages in pages_by_lang.items():
        (WEB / lang_prefix(lang)).mkdir(exist_ok=True)
        write_library(lang, reader_js)
        write_landing(books, lang_pages, lang)
        write_site_pages(lang_pages, lang)
    pages = pages_by_lang[DEFAULT_LANG]
    write_sitemap_page(books)
    write_sitemaps(books, pages_by_lang)
    write_books_json(books)
    write_llms(books, pages)
    write_robots()


if __name__ == "__main__":
    main()
