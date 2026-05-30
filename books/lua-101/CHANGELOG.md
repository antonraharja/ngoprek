# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.3.1] - 2026-05-30

### Changed
- Shortened the sidebar mini-project labels to "Mini-project: <name>"
  so the longest ones no longer get cut off (the Part is already the
  section header). Page titles are unchanged.

## [1.3.0] - 2026-05-30

### Added
- Part 0 expanded to five chapters (curriculum expansion, phase 1 of 7):
  - 0D Tracing a program by hand (desk-checking with trace tables).
  - 0E Naming and decomposition.
  Each ships with its homework solutions page. All code snippets shown
  were verified against Lua 5.4.

### Changed
- Updated the Part 0C solutions forward pointer to lead into 0D/0E.

## [1.2.1] - 2026-05-30

### Changed
- Widened the sidebar (288px to 350px) and set Part titles and page
  links to not wrap, so long labels stay on one line.
- Enlarged the content column (text/code measure 44rem to 50rem) to
  use more of the page.

### Fixed
- Sidebar page items now indent under their Part with a guide line.
  A CSS specificity clash (`aside.sidebar ul` overriding
  `.nav-section > ul`) had been cancelling the indent, leaving the
  page links flush against the caret.

## [1.2.0] - 2026-05-30

### Changed
- Sidebar Parts are now collapsible; only the Part containing the
  current page is expanded, keeping the list short so the current
  chapter stays in view without scrolling.
- Homework solution pages are no longer listed in the sidebar. They
  remain reachable through the in-page link at the end of each chapter
  and through the prev/next pager. Viewing a solution highlights its
  parent chapter and keeps that Part open.

## [1.1.0] - 2026-05-30

### Changed
- Redesigned the website stylesheet: teal/green palette, larger
  sans-serif body and tighter line measure for readability,
  teal-underlined headings, refined sidebar with current-page state,
  softer code blocks, labeled callouts (Note / Watch out / Try this),
  green homework blocks, card-style pager, zebra tables, focus-visible
  outlines, and full pandoc syntax-highlight coverage.
- Sidebar title is now a home link to the index page.

## [1.0.1] - 2026-05-30

### Changed
- Renamed the example character from Anton to Keiko across the book,
  exercises, and projects.
- Setup chapter prerequisites and section headers renumbered to start
  at 1 instead of 0; updated the internal step cross-reference.
- Text Adventure project page sample session now matches actual
  program output (description, exit order, prompt, completed session).
- Worded the chapter 9 accumulator note as `total = total + value`
  instead of "`+=` style" (Lua 5.4 has no `+=`).

### Fixed
- exercises/01/03-comments.lua failed to parse: a literal `]]` inside
  the multi-line comment body closed the comment early. Reworded so it
  parses and runs.
- Chapter 10 used a wrong Roblox path (`game.Workspace.Players...`);
  corrected to `game.Players.Keiko.Character`.
- Chapter 11 "Where Lua looks" referenced a non-existent
  `projects/04-text-adventure/main.lua`; repointed to the real
  `exercises/11/examples` folder.
- Text Adventure project page pointed `cd projects/04-text-adventure`
  at a folder with no `main.lua`; corrected to the `finished` subfolder.

## [1.0.0] - 2026-05-30

### Added
- Learning Lua 101 book for teens, with Roblox bridge.
- Part 0: Before you write code.
- Book source (book-src), built book (book), exercises, and projects.
- Build script (build.py) using pandoc.
- VERSION file tracking the release version.
