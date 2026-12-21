# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this repo is

Source and build for the static website ngoprek.org (learning materials). No package manager, tests, or linter. Book content, build code, output formats, and site files are kept apart so that each can change without touching the others.

| Directory | Holds | A change here affects |
|---|---|---|
| `books/<book>/` | Content only: Markdown, exercises, projects, `book.json`, `version`, `changelog.md` | That book |
| `engine/build.py` | Builds one book | All books |
| `engine/release.py` | A book's version and release date, used by both build scripts | All books and the website |
| `engine/build_landing.py` | Generates `web/index.html`, `web/sitemap.html`, the library page and `web/assets/reader.js`, the site pages (about, contact, terms), the XML sitemaps, `web/robots.txt`, `web/llms.txt`, `web/index.md` and `web/books.json` | The website |
| `formats/html/` | Web view: `template.html`, `style.css`, `reader.js` | All books and the library page |
| `formats/pdf/` | PDF: `print.css` | All books |
| `formats/strings.json` | Interface text per language. A language in `book.json` with no entry here stops the build | All books |
| `site/` | ngoprek.org only: landing page template (`landing.html`), sitemap page template (`sitemap-page.html`), library page template (`library-page.html`), site page template (`page.html`) and body fragments (`pages/<name>.html`, translations in `pages/<lang>/<name>.html`), `.htaccess`, `book.htaccess`, `site.json` (PDF name prefix, `base_url`, `site_name`, site `description`, `author`, `share_image`, `share_image_alt`, optional `content_signal` for robots.txt, `pages`: file name to title of each site page, optional `translations`: per language code the `description`, `share_image_alt`, `sitemap` link text and `pages` titles, `contact`: `name`, `email` and optional `same_as` (the person's profile URLs) for the homepage Organization JSON-LD, optional top-level `same_as` list of the site's own profile URLs, optional `repo_url` (GitHub link in the homepage footer), `license`: `content` and `code` licenses with name, SPDX id and URL, `code.file` naming the license text), `licenses/` (license texts; `apache-2.0.txt` is the code license),, `404.html`, `og-image.png` (1200x630), `favicon.svg`, `favicon.ico`, `apple-touch-icon.png` | The website |
| `web/` | Generated document root, deployed by `book.sh sync`. Do not edit | |

Each book's own `CLAUDE.md` covers its subject, content conventions, and versioning.

## Site version

`version` and `changelog.md` in the repo root version the website: `engine/`, `formats/`, `site/` and `book.sh`. Book releases are not site releases; each book has its own. Keep `version`, the git tag (`site/vX.Y.Z`) and the top dated `changelog.md` entry in sync on every site release; the commit subject ends in `bump to site X.Y.Z`. Neither file is deployed.

## Naming

All file and directory names are lowercase, including docs (`readme.md`, `changelog.md`, `version`, `summary.md`). Exceptions: `CLAUDE.md`, which Claude Code only loads under that name, and the repository root files `README.md`, `LICENSE`, `CONTRIBUTORS.md` and `SECURITY.md`. The root `version` and `changelog.md` are lowercase. A book's directory name in `books/` is also its path under `web/`.

## Commands

`book.sh` runs everything. Run it with no arguments for usage.

```
./book.sh add rust-101 --title "Rust 101" --version 1.0.0 --lang en "One-line description"   # create and build a book
./book.sh remove rust-101        # remove a book from books/, web/ and the landing page
./book.sh rebuild                # build every book into web/, then update site files
./book.sh rebuild lua-101        # build one book (several names allowed), then update site files
./book.sh rebuild --pdf DIR lua-101  # also regenerate print.html, and write PDFs to DIR
./book.sh rebuild --site         # only update site files and the landing page
./book.sh sync --dry-run         # preview a deploy
./book.sh sync                   # deploy web/ to production
python3 engine/build.py lua-101 --lang en     # build one language of one book
python3 engine/build.py lua-101 --out DIR     # write to DIR instead of web/lua-101/
```

`add`, `remove` and `rebuild` do not commit or deploy. For `add`, pass `--lang <code> <subtitle>` once per language; each language needs an entry in `formats/strings.json`. `remove` asks for the book name to be typed, and refuses a book with uncommitted changes or the last remaining book.

Requirements: Python 3 and pandoc. `--pdf` also needs headless Chrome (any of `google-chrome`, `chromium`, etc.) and optionally Ghostscript (`gs`) for page numbers.

PDFs are not published. `--pdf` takes an output directory and refuses one inside `web/`, so production stays an exact copy of `web/`. A build without `--pdf` keeps the existing `print.html` in `web/<book>/<lang>/`, so it can fall behind the HTML. Run `--pdf` when releasing.

`rebuild` copies `site/` with `rsync --delete`, excluding book directories. A file removed from `site/`, or the directory of a book removed from `books/`, is deleted from `web/`.

`sync` runs `rsync -avz --delete --exclude=/.private/ web/ <target>`, where `<target>` is the first line of `.sync-target` in the repo root (gitignored, not committed; sync stops if it is missing or empty). This publishes to production, including dotfiles (`.htaccess`), and deletes anything in the remote directory not present in `web/`, except `.private/`, which the host manages; do not run without explicit user request.

## Code blocks in books

A code block holds only what the reader types, so it can be copied and run without editing: no `$ `, `(gdb) `, `pbx*CLI> ` or `> ` prompts, no notes in brackets after a command. Shell commands go in a `bash` block. What they print goes in a separate block after a paragraph `Output:`. Lines typed into a program that is already running (gdb, the Asterisk console, a program reading commands) go in a `text` block after `Input:`; for a program session that is one block with every typed line in order, including answers to the program's questions, followed by the screen under `Output:`. An interactive command (an editor, a console, `ssh`) ends its block. The labels are `Output:` and `Input:` in every language.

## Book layout

- `book.json`: title, language codes, language names, per-language subtitle, optional per-language `keywords` list. No `keywords` entry means no keywords tag; `book.sh add` does not set it.
- `<lang>/summary.md`: source of truth for chapter order, part grouping, and the sidebar. A nested Markdown list; `## ` lines become collapsible part sections, list items become chapter links, and indented `-solutions.md` items become children.
- `<lang>/NN-slug.md`, `NN-slug-solutions.md`, `project-*.md`, `index.md`: pages.
- `exercises/NN/` (chapter number) with `homework/`, `homework/solutions/`, and for OSN also `osn/` and `osn/solutions/`. `projects/<name>/`.

## Build pipeline

The page shell is assembled in Python, not by pandoc:

- Pandoc converts only the Markdown body of each chapter to an HTML fragment (`--from gfm+definition_lists+fenced_divs+raw_html`), with `--preserve-tabs` so tabs in code blocks stay tabs (a Makefile recipe needs one); `pre` sets `tab-size: 4` in `style.css` and `print.css`. Python injects the sidebar, pager, and head into `formats/html/template.html`, which uses `$title$`, `$sidebar$`, `$body$`, and pandoc-style `$if(prev_url)$...$endif$` placeholders, because pandoc HTML-escapes template variables.
- Solution pages (`*-solutions.md`) are kept out of the sidebar (`is_solution`) but stay reachable through the in-page link at the end of each chapter and prev/next. When viewing a solution, the sidebar highlights its parent chapter (`highlight_href_for`).
- Pages listed in `summary.md` but missing on disk become stubs with a warning (placeholders are allowed).
- `exercises/` and `projects/` are also packed into `<book>-files.zip`, linked from the book root page. Entries are sorted with a fixed timestamp, so unchanged sources give an identical file.
- Licenses: the project is Apache 2.0 (`LICENSE`, copyright "Ngoprek.org contributors", listed in `CONTRIBUTORS.md`); each book has its own `license.md`, which `book.sh add` writes. Book text is CC BY 4.0, code in `exercises/` and `projects/` is Apache 2.0 (`site/site.json` `license`). Every book page and the landing page show a license line (`license` in `formats/strings.json` for book pages), the print cover carries it too, and the JSON-LD has a `license` URL. The code license text is written as `license.txt` into each copied `exercises/` and `projects/` and into the zip; a source `license.txt` there stops the build.
- `exercises/` and `projects/` are copied to the output with a generated `index.html` per directory (`dir-listing` / `dir-breadcrumb` / `dir-list` classes); Apache autoindex is not relied on.
- The PDF build concatenates all chapters into `print.html` and uses Chrome's `--print-to-pdf`, so inline SVG flowcharts are preserved. `gs` stamps page numbers. Relative links in `print.html` are rewritten to the live site (`absolute_links`), so the PDF has no `file://` links.
- The language switcher links to `../<lang>/<same-name>.html`, so pages must use the same filename in every language.

Markdown extensions handled by the engine:

- Flowcharts: a fenced ` ```flowchart ` block compiles to inline SVG (no JS). One statement per line: `N <id> <shape> <row> <col> <text>` where shape is `oval | action | decision` and `|` in text is a line break, and `E <from> <to> [label=word] [route=back|down]` for edges. See `render_flowchart` and the `FC_*` constants.
- Source links: a Markdown link into `../exercises/` or `../projects/` gets `class="src-link"` and opens in a new tab. Do not write these as raw HTML. Inline code naming an existing path, such as `` `exercises/07/01-hello.lua` `` or a command containing one, is linked the same way (`link_source_paths`). A path that does not exist stays plain and prints a build warning. Code blocks are not linked.
- Tables: every generated `<table>` is wrapped in `<div class="table-wrap">`. Do not hand-wrap tables in Markdown.
- Callouts: `::: note`, `::: warn`, `::: try-this`, `::: homework`, closed with `:::`. Labels are CSS `::before` content in `style.css`: English by default, with `:lang(id)` rules for Indonesian pages.

## Search metadata

`render_seo_head` in `engine/build.py` writes the `<head>` metadata of each page, using `base_url` and `site_name` from `site/site.json`:

- Description: the book title plus the page's opening paragraphs, up to 155 characters. Solution pages use the book title plus the page title. A page with no usable paragraph uses the book subtitle.
- Keywords: per book and language, from `book.json`. Author: from `site/site.json`, in a meta tag and JSON-LD.
- Canonical URL, `hreflang` alternates (only for languages where the source page exists), Open Graph and Twitter tags with the site's share image (its URL carries a content hash, `?v=`), and JSON-LD (`Book` on a language's `index.html`, `TechArticle` on other pages, plus `BreadcrumbList`).
- `noindex, follow`: stubs and `exercises/`, `projects/` listings get a meta tag; `print.html` gets an `X-Robots-Tag` header from `site/book.htaccess`.

`web/sitemap.xml` is a sitemap index pointing to `web/sitemap-site.xml` (landing page and `sitemap.html`) and one `web/<book>/sitemap.xml` per book (book page and every indexable language page; a sitemap may only list URLs under its own directory). `lastmod` is the date of the source Markdown's last commit, and an index entry carries the latest date in its sitemap, so rebuild after committing content to update it.

`web/sitemap.html` lists every built book, language and indexable page, grouped by part in `summary.md` order with solution pages nested under their chapter. It is linked from the landing page.

## Output in web/

- `web/index.html`: generated from `site/landing.html`, with one link, subtitle, and version and release date line per built book in `books/`, sorted by title. Adding a book needs no change here. A book not yet built is left out with a warning. Its JSON-LD has `WebSite`, `Organization` and a `CollectionPage` with one `Book` per listed book.
- `web/<lang>/` (`web/id/`): the homepage and site pages in each `site.json` `translations` language, with a language switcher and `hreflang` links between the versions. English is at the root. A missing title, text or fragment stops the build. `sitemap.html`, `llms.txt` and `index.md` exist once, in English.
- `web/sitemap.html`: generated from `site/sitemap-page.html`.
- `web/library.html`, `web/<lang>/library.html`: generated from `site/library-page.html`; `web/assets/reader.js` is its script.
- `web/sitemap.xml`, `web/sitemap-site.xml`, `web/robots.txt`: generated by `engine/build_landing.py`.
- `web/about.html`, `web/contact.html`, `web/terms.html` (one per `site.json` `pages` entry): `site/page.html` with the body from `site/pages/<name>.html`, linked from the landing footer. An empty fragment gives a `noindex` page left out of `sitemap-site.xml` and `llms.txt`.
- `web/llms.txt` and `web/index.md`: the same Markdown summary of the site (books, languages, site pages, sitemaps).
- `web/books.json`: every book, language and indexable page in `summary.md` order. Read by the WebMCP tools (`list_books`, `get_book_pages`) that the landing page registers with `navigator.modelContext.registerTool` when the browser provides it.
- Version and release date: the version is the book's `version` file, the date is the one on the `changelog.md` heading for that version (`## [X.Y.Z] - YYYY-MM-DD`), read by `engine/release.py`. They are shown on the landing page, the language picker and under the title of each language's `index.html`, and set as `version` and `dateModified` in the book's JSON-LD. Without a dated entry for the current version the date is left out, with a build warning. Labels are `version` and `updated` in `formats/strings.json`.
- `web/<book>/`: `index.html` (language picker), `<lang>/` pages and a Markdown copy (`<page>.md`) of each page whose source exists (page links point to the `.md` copy, or to the `.html` stub when there is no source; each HTML page names its copy in `<link rel="alternate" type="text/markdown">`), `assets/`, `exercises/`, `projects/`, `<book>-files.zip`, `.htaccess`, `sitemap.xml`, and `<lang>/print.html`.
- JS: inline scripts (copy-to-clipboard button for `pre` blocks, sidebar collapse, WebMCP tool registration on the landing page) and one local file, `formats/html/reader.js`, copied to each book's `assets/reader.js` and to `web/assets/reader.js`, loaded with a content hash (`?v=`). No external scripts/CDNs.
- Reader data (`formats/html/reader.js`): read marks, bookmarks, a note per page, highlights in four colors with an optional note, and an optional owner name set on the library page (`owner`; a merge import keeps the stored one), kept in the browser's `localStorage` under `ngoprek-reader`; nothing goes to the server. Book pages pass page id, book title, library link and interface text in `<script type="application/json" id="reader-config">` (`reader_config` in `engine/build.py`); the interface text is the `reader` object in `formats/strings.json`, required for every book and site language. A highlight is stored as its text plus up to 32 characters before and after, so it survives rebuilds; one whose text is gone is kept but not shown, and the page says how many. `web/library.html` and `web/<lang>/library.html` (from `site/library-page.html`, `noindex`, not in the sitemaps or `llms.txt`, linked from the landing footer and each book page) list the data per book and language, with read progress from `books.json`, and export it to JSON or import it (merge or replace). Imports are validated; rejected entries are logged to the console as security events.

## Apache config

- `site/.htaccess` serves `/404.html` for missing pages, sets browser cache lifetimes for root files, 301-redirects `www.` hosts to the bare domain, 301-redirects the old URLs (`/lua/101/*`, `/python/101/*`, `/osn/informatika/*`, and `/lua/`, `/python/`, `/osn/` with or without `index.html`) to `/lua-101/`, `/python-101/`, `/osn-informatika/`, 301-redirects the renamed python-101 project files (`starter.py`, `finished.py`) and the python-101 pages, projects and exercise files renamed in 1.2.0, 301-redirects the two renumbered go-101 Chapter 43 examples, the go-101 Chapter 16 example moved to Chapter 17, and the renamed or moved go-101 homework files, and answers `410 Gone` (body from `/404.html`) for the formerly published PDFs and the removed exercise files listed there. A `Redirect gone` line takes precedence over a file on disk, so remove it before reusing that path.
- `site/.htaccess` also serves `<page>.md` for `<page>.html` and `<dir>/index.md` for `<dir>/`, when that file exists and `Accept` contains `text/markdown`. Book directories have no rewrite rules, so this covers the homepage and every book page. It sends a `Link` header (llms.txt, Markdown alternate, sitemap) on the homepage, `Vary: Accept` on `.html` and `.md`, serves `.md` as UTF-8 `text/markdown` with `X-Robots-Tag: noindex, follow`, and `llms.txt`/`robots.txt` as UTF-8. Adding rewrite rules to `site/book.htaccess` would stop these from applying in book directories.
- `site/book.htaccess` becomes each book's `.htaccess`: `mod_expires` caching per MIME type (HTML 1 hour, CSS and JS 1 week; stylesheet and script URLs carry a content hash, `?v=`, so a changed file is fetched immediately), `X-Robots-Tag: noindex` for `print.html`, plus `AddType` and a `Content-Type` header serving source files (`.lua`, `.py`, `.go`, `.c`, `.h`, `.cpp`, `.mod`, `.sh`, `.txt`, `.conf`, `.log`, `.yaml`, `.ini`, `.local`, `.logrotate`, and files named `Makefile`) as UTF-8 `text/plain` with `X-Robots-Tag: noindex, follow`, so they display in the browser instead of downloading and stay out of search results. The header is needed because the host ignores the charset in `AddType` and `AddCharset`.
- The remote `.private/` directory belongs to the host and is not in the repo; `sync` excludes it.
