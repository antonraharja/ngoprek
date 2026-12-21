# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.11.11] - 2026-12-21

### Changed

- Sessions with a running program show the typed lines in their own
  block under "Input:", without the `> ` prompt, and the screen under
  "Output:".

## [1.11.10] - 2026-12-07

### Added
- Sitemap page (`/sitemap.html`) listing every book, language and page, linked
  from the landing page.
- XML sitemap per book at `/<book>/sitemap.xml`. `/sitemap.xml` is now a sitemap
  index.

### Changed
- Source files are sent with `X-Robots-Tag: noindex, follow`, keeping them out of
  search results.
- The formerly published PDFs return `410 Gone`.

## [1.11.9] - 2026-11-05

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

## [1.11.8] - 2026-11-05

### Added
- `lua-101-files.zip` with all exercises and projects, linked from the book's
  root page.
- Chapter 31 lists the language differences between Lua and Luau.

### Fixed
- Errors from a full review of the book: wrong statements about Lua, stated
  errors and output, solutions that did not solve the task, and links.
- Part 7: coin shape and position, snippets that needed objects not yet created,
  player-list exercises that printed nothing, and Roblox statements. Not run in
  Roblox Studio.
- Indonesian flowchart labels, which were in English, and Indonesian comments.

## [1.11.7] - 2026-11-05

### Changed
- Homework 17/03 now tests an average above 20. Homework 14/02 now prints where
  the word starts and ends, and chapter 14 no longer uses `if` before chapter 16.

### Fixed
- Errors in the text and solutions of chapters 02 to 06, 10 to 14, 16 to 19 and
  28, and in the Flowchart, Number Guess and Text Adventure projects.
- `Health` in the chapter 30 solutions now ignores a negative amount.
- Text Adventure exits are now sorted, because `pairs` gave them in a random
  order.

## [1.11.6] - 2026-06-04

### Changed
- Setup chapter: removed the "Get the book files" section. The book is read
  online; readers install Lua, a code editor, and a terminal, then verify
  with a hello-world file they create themselves. Exercise files are accessed
  from the Exercises section of the book.

## [1.11.5] - 2026-06-04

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

## [1.11.4] - 2026-05-31

### Added
- Copy button on all code blocks: appears on hover, copies code to clipboard,
  shows brief "Copied" confirmation. Falls back to text selection if the
  Clipboard API is unavailable.

### Changed
- Rephrased the book introduction to frame Lua as a first programming language
  for beginners rather than positioning the book as Roblox-oriented. The Roblox
  connection is still described accurately in the intro and in Part 7.

## [1.11.3] - 2026-05-31

### Changed
- Tightened the prose throughout the book to read shorter without
  dropping any topic. Every chapter (01-35), every homework solutions
  page, and every mini-project had its explanatory text trimmed:
  shorter sentences, less filler and repetition. Headings, callout
  boxes, code blocks, flowcharts, and all homework problems are
  unchanged, so structure and meaning stay intact. Chapter prose dropped
  ~2,300 words; solutions and projects dropped ~1,900.

## [1.11.2] - 2026-05-31

### Fixed
- On mobile the page no longer renders slightly wider than the screen
  (forcing a zoom-out to read). The single-column layout used
  `grid-template-columns: 1fr`, which is `minmax(auto, 1fr)`; the `auto`
  minimum is the column's min-content, so a wide descendant (a code line or
  a long file path like `exercises/07/01-hello.lua`) stretched the column
  past the viewport. The track is now `minmax(0, 1fr)` with `min-width: 0`
  on `main`, and inline `code` gets `overflow-wrap: anywhere` so long path
  tokens wrap instead of forcing width. Code blocks (`pre`) still scroll.

## [1.11.1] - 2026-05-31

### Added
- The PDF (`python3 build.py --pdf`) now has a centred page number at the
  bottom of every page. Chrome's `--print-to-pdf` cannot run a custom footer
  template and Blink ignores CSS `@page` margin-box counters, so the numbers
  are stamped in a second pass with Ghostscript (`gs`) via an `EndPage` hook.
  Numbers match the physical page index (cover = 1). If `gs` is unavailable
  the build still produces the PDF, just without numbers.

## [1.11.0] - 2026-05-31

### Added
- `python3 build.py --pdf` now produces a single-file PDF of the whole book
  at `book/learning-lua-101.pdf`. It concatenates every chapter (in
  SUMMARY.md order) into `book/print.html` behind a cover page and a table
  of contents, then renders it with headless Chrome's `--print-to-pdf`.
  Pandoc still does all Markdown-to-HTML; Chrome only paginates the finished
  page, so the PDF keeps the inline-SVG flowcharts, Lua syntax highlighting
  and callout boxes that a pandoc-to-LaTeX route would drop on a machine
  without an SVG converter. A new print-only stylesheet
  `book-src/assets/print.css` sets A4 page size, per-chapter page breaks,
  background preservation and code-line wrapping. Plain `python3 build.py`
  is unchanged and still builds only the HTML site.

## [1.10.0] - 2026-05-31

### Changed
- On mobile (≤940px) the sidebar is now an off-canvas overlay opened by a
  fixed burger button in the top-left corner, instead of sitting stacked
  above the content. It slides in from the left over a dimmed backdrop;
  tapping the backdrop or the burger (now an X) closes it. Navigating to a
  page reloads and resets the toggle, so it closes on link tap too. The
  toggle is pure CSS (a hidden checkbox), keeping the no-JS build. This
  frees the full screen width for reading content.

## [1.9.4] - 2026-05-31

### Fixed
- Sidebar no longer overflows the viewport on mobile. The single-column
  grid couldn't shrink below the widest `white-space: nowrap` link, so the
  highlighted current chapter pushed the page past the screen edge. On
  narrow screens the chapter links and part headings now wrap, and the
  grid/sidebar use `min-width: 0`.

## [1.9.3] - 2026-05-31

### Fixed
- Wide tables now sit in a `.table-wrap` container with `overflow-x: auto`,
  so they scroll horizontally on narrow screens instead of cramping. The
  build wraps each pandoc-generated `<table>` automatically.

## [1.9.2] - 2026-05-31

### Added
- Setup chapter now has a "How the example code is organised" section:
  exercise folders are numbered to match the chapter, and each holds
  example files, a homework/ folder, and a homework/solutions/ folder.

### Fixed
- README had stale paths from before the renumber (`exercises/01/...`,
  `book-src/00-setup.md`); updated to the current layout and added a note
  on the folder-per-chapter structure.

## [1.9.1] - 2026-05-31

### Changed
- Updated the "four flowchart shapes" table to name the real shapes
  (rounded oval, rectangle, diamond, arrow) instead of the old ASCII
  bracket notation, and fixed the broken arrow row. Removed the other
  now-stale "drawn with brackets" / "labels in < >" references in the
  flowchart solution pages, since flowcharts are SVG now.

## [1.9.0] - 2026-05-31

### Added
- Flowcharts now render as clean inline SVG, generated at build time
  from a small ```flowchart DSL (nodes on a grid + edges). No external
  libraries or runtime JavaScript. build.py gained the renderer; the CSS
  gained flowchart styles in the teal/green palette.
- A shapes legend (oval / action / diamond / arrows) under "The four
  flowchart shapes".

### Changed
- Replaced all 14 ASCII-art flowcharts across Part 1 (chapters 2 and 3,
  their solutions, and the Part 1 mini-project) with SVG; the plain-text
  versions were removed.

## [1.8.0] - 2026-05-30

### Added
- Part 7 (Bridge to Roblox) expanded to five chapters plus a second
  mini-project, completing the curriculum (every part now has five
  chapters):
  - 32 Instances and the Explorer.
  - 33 Events and connections.
  - 34 Services and the data model.
  - 35 leaderstats and value objects.
  - Mini-project: Collect-All-Coins.
  These are Roblox/Luau chapters (they run in Studio, not the terminal);
  all snippets are valid Lua 5.4 syntax and follow the verified patterns
  from the existing Roblox project.

### Changed
- Updated the Lua-to-Luau chapter and the Touch-to-Collect Coin project
  forward pointers to lead into the new Part 7 chapters and project.

## [1.7.0] - 2026-05-30

### Added
- Part 6 (A taste of objects) expanded to five chapters plus a second
  mini-project:
  - 28 Many objects together (lists of instances, looping methods).
  - 29 Inheritance in depth (override, call/extend the parent).
  - 30 Designing a small class (encapsulation, a clean public surface).
  - Mini-project: Monster Battle.
  Every OOP example and exercise verified against Lua 5.4.

### Changed
- Renumbered the Luau chapter (28 -> 31) to make room. Now 01-31,
  contiguous. Updated cross-references, headings, links, and SUMMARY.
  Verified: 71 pages build clean, no broken links, Lua 178 pass / 4
  intentional fails.

## [1.6.0] - 2026-05-30

### Added
- Part 4 (Decisions and repeating) expanded to five chapters plus a
  second mini-project:
  - 17 Boolean logic in depth (truthy/falsy, and/or returning values,
    short-circuit, the `x or default` trick).
  - 19 Nested loops (loops inside loops, grids and triangles).
  - 20 Loop patterns (accumulate, count, search, flag).
  - Mini-project: Rock-Paper-Scissors.
  All examples and exercises use only Part 1-4 concepts (no functions,
  tables, or ipairs, which come later); every snippet verified.

### Changed
- Renumbered chapters 17-25 up to make room (now 01-28, contiguous).
  Updated all cross-references, exercise folders, headings, links, and
  SUMMARY. Verified: 64 pages build clean, no broken links, Lua 178
  pass / 4 intentional fails.

## [1.5.0] - 2026-05-30

### Added
- Part 3 (The basics) expanded to five chapters: new 14 Working with
  text (string.sub, string.find, string.gsub), with solutions and
  verified exercises.
- Part 5 (Data and reusable code) expanded to five chapters: new 21 The
  table library (concat, sort with comparators, unpack), with solutions
  and verified exercises.

### Changed
- Renumbered chapters 14-23 up to make room for the two new chapters
  (now 01-25, contiguous). Updated all cross-references, exercise
  folders, headings, links, and SUMMARY. Verified: 57 pages build
  clean, no broken links, Lua 178 pass / 4 intentional fails.

## [1.4.0] - 2026-05-30

### Changed
- Restructured the book to start at Part 1. The old Part 0 became
  Part 1 and every part shifted up by one (now Parts 1-7).
- Renumbered all chapters into one clean sequence 01-23. The former
  paper chapters (0A-0E) are now 01-05; all numbered chapters moved up
  accordingly. Project files keep their names and links.
- Updated every cross-reference, exercise path, heading, and SUMMARY
  entry to the new numbers (verified: build clean, no broken links,
  Lua 178/4-intentional, all sampled cross-refs correct).

### Added
- Part 2 (Getting started) expanded to five chapters with three new
  ones, each with homework + a solutions page and verified exercises:
  - 08 Comments and notes to yourself.
  - 09 The print toolkit.
  - 10 Reading error messages.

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
