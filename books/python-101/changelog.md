# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.2.1] - 2026-12-21

### Added
- Chapter 9 example `exercises/09/02-sep-and-end.py` with a Try this for
  `sep=` and `end=`.
- Chapter 18 "A running total" section. Chapter 21a "Swapping two
  variables" section (moved from Chapter 11).
- Ubuntu output (pygame 2.6.1) for the Rect whole-number example and the
  avx2 RuntimeWarning that Ubuntu's pygame prints.
- "How to think about it" and "Common mistakes" on every Part 1 solution.
- Chapter 36 state diagram as a flowchart; a solution for the Chapter 36
  Try this; "Next things to learn" (image flip and scale, animation,
  background music, saving a score to a file) at the end of the final
  project.

### Changed
- Homework problems and Try this prompts that repeated a chapter example or
  gave away a homework answer were replaced: Chapters 2, 3, 4, 10, 14, 16,
  17, 19, 20, 25, 26 and 29.
- Chapter 6: winget command with `--accept-package-agreements
  --disable-interactivity`, first-run questions, Ubuntu 26.04, numbered step
  7 for the example files, zip extraction on Ubuntu.
- Chapter 11 is shorter; Chapter 12 recaps string gluing instead of teaching
  it a third time. The Rect whole-number section moved from Chapter 34 to
  34a.
- Chapter 16: nested `if` comes after `elif`. Chapter 18: stopping a loop
  that never ends comes right after `while`.
- `.isdigit()` replaced by `.isdecimal()`.
- Titles: Chapter 36 "Images, sound and game states"; "Final project:
  Collect-All-Coins"; page titles of Chapter 2 and the Part 2 and Part 5
  projects match the sidebar. "Where next" moved from Chapter 36a to the
  final project.
- Indonesian: one set of solution labels on every page; "Flowchart",
  "loop", "di-install", "di-unpack" and other terms as in the book's term
  list; calques and mistranslations in Part 1 rewritten.
- Project 05 prices read `50 gold`; spawn heights keep objects below the
  score text.

### Fixed
- Chapter 6: the last traditional Windows installer is for Python 3.15, not
  3.16.
- Chapter 34: assigning to a Rect's `width` or `height` changes its size.
- Chapter 33 solutions: the symptom of checking a click outside the event
  loop. Chapter 36 homework: the Pause starter's placeholder is inside the
  event loop; the missed-coins starter says to remove `kill()`.
- Chapter 10 solutions: an unclosed quote is reported before other syntax
  errors. Chapter 23 solutions: the `counts = {}` mistake. Chapter 25
  solutions: what happens without `global`.
- Chapter 13 hypotenuse starter no longer contains the answer.
- Chapter 22 refers to `len` in Chapter 12; Chapter 29 refers to
  Chapter 36a; the Chapter 23 KeyError example no longer reuses `player`.
- Flowchart layout in the Part 1 project and the Chapter 3 bedtime solution.
- US spelling (liter, pajamas, savory, period, practicing).

## [1.2.0] - 2026-12-21

### Added
- Chapter 36 "Images, sound and sprites" and 36a "Sprites and groups":
  `image.load`, `convert_alpha`, `blit`, `mixer.Sound`, game states,
  `pygame.sprite.Sprite` subclasses, `Group`, `spritecollide`, where to go
  next. Exercises in `exercises/36/` with local PNG and WAV assets.
- Continuation pages 21a "Tuples and scope", 22a "More about lists" and
  34a "Delta time and a Player class".
- Ubuntu 26.04 as a second reader system next to Windows 11.
- Sections on blocks and indentation (16), order of operations, `+=`,
  `round()` and float imprecision (13), ask-until-valid loops and
  `continue` (18), print versus return, keyword arguments, `global` and
  `UnboundLocalError` (21, 21a), lists of dictionaries and dictionaries
  with number keys (23), removing items while looping (24, 28),
  `__name__ == "__main__"`, file-name shadowing and `__pycache__` (25),
  `__str__` (26), class versus instance attributes and aliasing (27),
  composition (28), a child class with its own attributes calling
  `super().__init__()` (29), the `_name` convention (30), frames, `Rect`
  whole numbers and delta time (31, 34).
- New example files for every new section, each referenced from its page.

### Changed
- Chapter 6 rewritten for Windows 11 (Python install manager,
  `winget install 9NQ7512CXL7T`) and Ubuntu (`python-is-python3`). The
  working folder is `C:\Workspace\Python\` or `~/Workspace/Python/`, and
  every command runs from there.
- pygame is installed as `pygame-ce` on Windows (upstream pygame has no
  Python 3.14 wheels) and as `python3-pygame` on Ubuntu.
- Chapters 7-9 no longer use variables or f-strings; variables and
  f-strings are taught in Chapter 11. Comments are taught only in Chapter 8,
  with Ctrl + / in VS Code.
- Chapter 26 teaches classes from the start; inheritance is only in
  Chapter 29. Part 7 code uses classes.
- Chapter 24 is "Working with lists".
- Program output is shown in `Output:` blocks, typed input in `Input:`
  blocks, crashes with their real traceback.
- Every example, starter and solution file has a header with a
  `Run with:` line; starters hold the problem text and no answers.
- Rock-Paper-Scissors is now first to 3 with a score. Coin Collector uses
  classes, a timer, restart and a best score. Collect-All-Coins is the
  final project, after Chapter 36.
- Code comments in the Indonesian pages are in English, the same as the
  exercise files.
- US spelling in the English pages and files.
- Renamed pages (old URLs redirect): `16-if-elif-else`, `22-lists`,
  `23-dictionaries`, `24-working-with-lists`, `25-modules-and-import`,
  `26-classes-and-objects`, `27-attributes-and-instances`,
  `project-03a-rock-paper-scissors`, `project-05a-monster-battle`,
  `project-06a-collect-all-coins`, and the matching `projects/` folders.
- Renamed exercise files (old URLs redirect): `13/04-text-to-number.py`,
  `18/01-for-loop.py`, `18/03-ask-until-valid.py`,
  `26/02-string-methods.py`, `07/03-comments.py` to `08/02-switch-off.py`,
  `15/homework/03-levels-to-go.py`, `15/homework/04-average-score.py`,
  `17/homework/01-default-color.py`, `22/homework/01-favorite-games.py`,
  `27/03-inheritance.py` to `29/03-own-attribute.py`,
  `31/homework/02-background-color.py`.

### Fixed
- Importing a module runs the file (Chapter 25 said nothing runs).
- Text Adventure pointed to Chapter 27 for inheritance; it is Chapter 29.
- Format spec table (`{x:d}`, `{x:10}` alignment), floor division wording,
  `math.floor` wording, the `\n` explanation, the two error shapes in
  Chapter 10, the `input()` and `None` example, the `>` common mistake in
  Chapter 16, the nested-loop variable claim, the shared class attribute
  claim, the missing `self` explanation.

### Removed
- Homework files whose problem was replaced: `27/homework/04-inheritance.py`,
  `30/homework/01-counter.py`, `35/homework/03-collect.py` (with their
  solutions) return `410 Gone`.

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
