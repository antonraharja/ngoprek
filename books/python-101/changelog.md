# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.1.7] - 2026-12-21

### Changed

- Sessions with a running program show the typed lines in their own
  block under "Input:", without the `> ` prompt, and the screen under
  "Output:".

## [1.1.6] - 2026-12-07

### Added
- Sitemap page (`/sitemap.html`) listing every book, language and page, linked
  from the landing page.
- XML sitemap per book at `/<book>/sitemap.xml`. `/sitemap.xml` is now a sitemap
  index.

### Changed
- Source files are sent with `X-Robots-Tag: noindex, follow`, keeping them out of
  search results.
- The formerly published PDFs return `410 Gone`.
- Removed exercise files of chapters 24 and 31 to 35 return `410 Gone`.
- `starter.py` and `finished.py` in `projects/06-coin-collector/` and
  `projects/collect-all-coins/` redirect to the current project file.

## [1.1.5] - 2026-11-05

### Added
- "All books" link to the landing page on chapter pages, the language picker and
  file listings.
- Inline paths to exercises and projects link to the file and open in a new tab.
- Search and sharing metadata on each page.

### Changed
- Source files are served as UTF-8 plain text, so they display in the browser.
- Links in `print.html` point to the live site.

### Removed
- PDFs are no longer published on the website.

### Fixed
- Sidebar: long headings and chapter links wrap, the language switcher stays on
  one line, and the mobile menu button no longer covers scrolled links.

## [1.1.4] - 2026-11-05

### Added
- `python-101-files.zip` with all exercises and projects, linked from the book's
  root page.

### Changed
- Setup Method B uses the Python install manager, and chapter 31 uses
  `python -m pip`. Chapter 31 also gives `pygame-ce` as the fallback when pygame
  will not install. Not run on Windows.
- Augmented assignment no longer appears before chapter 33, where it is explained.

### Fixed
- Errors from a full review of the book: wrong statements about Python, stated
  errors and output, leftovers from lua-101, broken links, and Indonesian wording.

## [1.1.3] - 2026-11-05

### Changed
- Rewrote the exercises for chapters 24 and 31 to 35 and the Coin Collector and
  Collect-All-Coins projects to match the chapters, which named files that did
  not exist. Files no page names were removed.
- Homework 17/03 now tests an average above 20. Homework 14/02 now prints `True`
  or `False`, and chapter 14 no longer uses `if` before chapter 16.
- Renamed `04-nil-mystery.py` to `04-none-mystery.py` and `01-sub.py` to
  `01-slice.py`.

### Fixed
- Errors in the text and solutions of chapters 02 to 06, 09 to 14, 16 to 18, 21,
  22, 25, 26, 28 and 30 to 35, and in the Flowchart, Number Guess, Text Adventure,
  Inventory, Coin Collector and Collect-All-Coins projects.
- `Health` in the chapter 30 solutions now ignores a negative amount.
- The chapter 35 countdown now starts at 10.

## [1.1.2] - 2026-06-04

### Changed
- Setup chapter: removed the "Get the book files" section. The book is read
  online; readers install Python, a code editor, and a terminal, then verify
  with a hello-world file they create themselves. Exercise files are accessed
  from the Exercises section of the book.

## [1.1.1] - 2026-06-04

### Added
- Exercises and projects are now part of the web output: `build.py` copies
  `book-src/exercises/` and `book-src/projects/` into `book/` and generates a
  browsable `index.html` with breadcrumb navigation for every subdirectory.
  The book landing page links to both sections.
- `book-src/.htaccess` with Apache `mod_expires` cache rules, copied to
  `book/` on every build. HTML: 1 hour; CSS: 1 week; source files: 1 day;
  images and fonts: 1 month.

### Changed
- Book-specific config (title, PDF basename, languages, subtitles) extracted
  from `build.py` into `book.json` at the repo root. `build.py` and
  `book-src/template.html` are now identical across all book repos.
- `exercises/` and `projects/` moved from the repo root into `book-src/`.
- Build wipes each language output directory before rebuilding, removing
  stale pages automatically.

## [1.1.0] - 2026-06-03

### Added
- Bahasa Indonesia translation of all 79 chapters, solutions pages, and mini-projects.
- Multilanguage build system: `book-src/en/` and `book-src/id/` source trees, output to `book/en/` and `book/id/`.
- Root landing page (`book/index.html`) for language selection.
- Language switcher in sidebar footer linking between English and Indonesian versions.
- Stub pages for untranslated content with a link to the English version.
- `--lang` flag on `build.py` to rebuild a single language.

## [1.0.0] - 2026-06-03

### Added
- Learning Python 101: a Python 3 programming book for teenagers.
- 35 chapters across 7 parts, each with homework, solutions, and exercises.
- Part 1: Before you write code (concepts, flowcharts, tracing, decomposition).
- Part 2: Getting started (setup, hello world, comments, print, error messages).
- Part 3: The basics (variables, strings, numbers, text, input).
- Part 4: Decisions and repeating (if/elif/else, boolean logic, loops, patterns).
- Part 5: Data and reusable code (functions, lists, dicts, list methods, modules).
- Part 6: A taste of objects (methods, classes, OOP, inheritance, class design).
- Part 7: Bridge to pygame (game loop, drawing, events, movement, score/text).
- Two pygame mini-projects: Coin Collector and Collect-All-Coins.
- Inline SVG flowcharts rendered at build time from a custom DSL.
- Static HTML site built by build.py using pandoc.
- PDF export via headless Chrome with Ghostscript page numbers.
- Collapsible sidebar, mobile off-canvas nav, copy buttons on code blocks.
- Per-chapter exercise folders with homework starters and solutions.
- Mini-projects at the end of each part.
