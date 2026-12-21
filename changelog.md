# Changelog

Changes to the ngoprek.org website: the build engine (`engine/`), the
output formats (`formats/`), the site files (`site/`) and `book.sh`. Each
book has its own `version` and `changelog.md` in `books/<book>/`.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.2.5] - 2026-12-21

### Changed

- `site/.htaccess`: `/go-101/exercises/16/05-and-or-not.go` redirects
  (301) to `exercises/17/05-and-or-not.go`, where go-101 1.1.6 moved the
  same program, in place of `410 Gone`.

## [1.2.4] - 2026-12-21

### Changed

- `site/.htaccess`: 301 redirects for the python-101 pages, projects and
  exercise files renamed in python-101 1.2.0, and `410 Gone` for the
  replaced python-101 homework files. Listed in `CLAUDE.md`.

## [1.2.3] - 2026-12-21

### Changed

- `site/.htaccess`: 301 redirects for the renumbered go-101 Chapter 43
  examples and the renamed or moved go-101 homework files, and `410 Gone`
  for the removed go-101 exercise files. Listed in `CLAUDE.md`.

## [1.2.2] - 2026-12-21

### Changed

- Rebuilt all books with copyable code blocks: commands without
  prompts, output under `Output:`, typed input under `Input:`.
  Documented the rule in `CLAUDE.md`.

## [1.2.1] - 2026-12-21

### Added

- Owner name field on the library page. Stored in the reader data as
  `owner` and written to the JSON export. Import and merge keeps the
  stored name and takes the file's name only when none is stored;
  import and replace takes the file's name.

### Changed

- Reader toolbar buttons show an icon before the label. At widths of
  940px and below the toolbar shows only the icons, on one line, with
  the label kept as the button's `aria-label` and `title`. The read
  button at the end of the page keeps its label.

### Fixed

- JavaScript served as `application/x-javascript` (the host's type for
  `.js`) is cached for one week, in `site/.htaccess` and
  `site/book.htaccess`.

## [1.2.0] - 2026-12-21

### Added

- Reader tools on book pages, kept in the browser's localStorage only:
  mark a page read or unread, bookmark a page, a note per page, and
  highlights in four colors with an optional note per highlight. Read
  and bookmarked pages are marked in the sidebar. Script in
  `formats/html/reader.js`, copied to each book's `assets/reader.js`.
- Library page (`/library.html`, `/id/library.html`, noindex) listing
  bookmarks, notes, highlights and read pages per book and language,
  with read progress, JSON export, and import that merges into or
  replaces the stored data.
- Browser cache lifetime for JavaScript in `site/.htaccess` and
  `site/book.htaccess`.

### Changed

- The terms page describes the data kept in browser storage.

## [1.1.0] - 2026-12-21

### Added

- Version and release date of each book on the landing page, on the
  book's language picker and under the title of each language's
  introduction page, and as `version` and `dateModified` in the book's
  JSON-LD. Read from the book's `version` file and the matching
  `changelog.md` entry by `engine/release.py`.
- `version` and `changelog.md` for the website.
- A button that collapses the book sidebar on desktop.

### Changed

- The book sidebar is 300px wide.

## [1.0.0] - 2026-12-12

### Added

- Landing page with one entry per built book, in English and Indonesian,
  and the About, Contact and Terms pages.
- Book build: pages from Markdown with pandoc, sidebar from `summary.md`,
  solution pages, flowcharts as inline SVG, links to source files,
  callouts, generated listings of `exercises/` and `projects/`, a zip of
  both, and `print.html` with optional PDFs.
- Search metadata: descriptions, canonical URLs, `hreflang`, Open Graph,
  JSON-LD, sitemaps, `sitemap.html`, `robots.txt`, `llms.txt`,
  `index.md` and `books.json` with WebMCP tools on the landing page.
- Markdown copy of every page, served for `Accept: text/markdown`.
- Apache configuration: redirects from old URLs, `410 Gone` for removed
  files, caching, and source files served as UTF-8 text.
- Licenses: Apache 2.0 for the project and the code, CC BY 4.0 for the
  book text.
