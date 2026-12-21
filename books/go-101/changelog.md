# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.1.3] - 2026-12-21

### Changed

- Sessions with a running program show the typed lines in their own
  block under "Input:", without the `> ` prompt, and the screen under
  "Output:".

## [1.1.2] - 2026-12-07

### Added
- Sitemap page (`/sitemap.html`) listing every book, language and page, linked
  from the landing page.
- XML sitemap per book at `/<book>/sitemap.xml`. `/sitemap.xml` is now a sitemap
  index.

### Changed
- Source files are sent with `X-Robots-Tag: noindex, follow`, keeping them out of
  search results.
- The formerly published PDFs return `410 Gone`.
- Removed exercise file `exercises/21/homework/04-swap.go` and its solution
  return `410 Gone`.

## [1.1.1] - 2026-11-26

### Fixed
- Links to the old web chapter numbers (31 to 35) and the old guestbook project
  (`project-06-guestbook`, `projects/06-guestbook/`) now redirect to their new
  places (chapters 40 to 44, `project-08-guestbook`).

## [1.1.0] - 2026-11-26

### Added
- Part 7, Command-line tools: files and `defer`, command-line arguments and
  flags, errors in depth, testing with `go test`, time and dates, and the To-do
  Tool mini-project.
- Part 8, Doing things at the same time: goroutines, channels, sharing data
  safely, `select`, timeouts and `context`, and the Duplicate Finder
  mini-project.
- Part 10, Real apps: building and calling JSON APIs, logging, configuration
  and shipping, structuring a larger program, and the Expense Tracker final
  project.

### Changed
- The web part is now Part 9, with chapters renumbered from 31–35 to 40–44 and
  the Guestbook project renumbered to 08. It uses the new chapters on errors,
  testing and concurrency.
- Book description and keywords reflect the new goal: writing small, useful
  apps.
- Indonesian pages keep common technical terms in English (client, test, loop,
  method, module, library, key, route, form, timeout, output and others)
  instead of translating them.

## [1.0.2] - 2026-11-05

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

## [1.0.1] - 2026-11-05

### Added
- `go-101-files.zip` with all exercises and projects, linked from the book's
  root page.

### Fixed
- Errors from a full review of the book: stated output and error messages, the
  number-guessing flowchart layout, and wording. Indonesian code comments are
  now translated.

## [1.0.0] - 2026-11-05

### Added

- Chapters 01 to 35, homework solutions and ten mini-projects, in English and
  Indonesian.
- Exercises and project code in Go, using the standard library only.
