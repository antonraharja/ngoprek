# Changelog

Changes to the ngoprek.org website: the build engine (`engine/`), the
output formats (`formats/`), the site files (`site/`) and `book.sh`. Each
book has its own `version` and `changelog.md` in `books/<book>/`.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.2.1] - 2026-12-21

### Added

- A name field on the library page, noting whose library it is. Stored
  with the reader data as `owner` and included in the JSON export. An
  import that merges keeps the stored name when there is one; an import
  that replaces takes the file's name.

### Changed

- The reader toolbar buttons have icons. Below 941px wide the toolbar
  shows only the icons, on one line; the label stays as the button's
  accessible name and tooltip.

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
