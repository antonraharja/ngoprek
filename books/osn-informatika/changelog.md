# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.2.4] - 2026-12-07

### Added
- Sitemap page (`/sitemap.html`) listing every book, language and page, linked
  from the landing page.
- XML sitemap per book at `/<book>/sitemap.xml`. `/sitemap.xml` is now a sitemap
  index.

### Changed
- Source files are sent with `X-Robots-Tag: noindex, follow`, keeping them out of
  search results.
- The formerly published PDFs return `410 Gone`.

## [1.2.3] - 2026-11-05

### Added
- "All books" link to the landing page on chapter pages, the language picker and
  file listings.
- The remaining inline paths to `exercises/` and `projects/` link to their folder
  and open in a new tab.
- Search and sharing metadata on each page.

### Changed
- Source files are served as UTF-8 plain text, so they display in the browser.
- Links in `print.html` point to the live site.

### Removed
- PDFs are no longer published on the website.

### Fixed
- Sidebar: long headings and chapter links wrap, the language switcher stays on
  one line, and the mobile menu button no longer covers scrolled links.

## [1.2.2] - 2026-11-05

### Added
- `osn-informatika-files.zip` with all exercises and projects, linked from the
  book's root page. Bab 01 has a step to download and unpack it.

### Fixed
- Errors from a full review of the book: solutions, stated answers, overflow and
  complexity claims, and input limits in projects 04 and 05. The activity
  scheduling solution now handles zero-length activities.
- Commands that did not work in PowerShell. Not run on Windows.

## [1.2.1] - 2026-09-24

### Changed
- Bab 01 compiler setup rewritten (id and en). Method A installs MinGW-w64
  through winget with the exact package ID
  `BrechtSanders.WinLibs.POSIX.UCRT`, including the `winget` availability
  check, first-run prompt, window restart, and manual `PATH` fix. Method B
  installs Visual Studio with the "Desktop development with C++" workload
  and uses `cl` from Developer PowerShell for VS, with a g++-to-`cl` flag
  table and a note that judges compile with g++.
- Bab 01 terminal, test, workflow, troubleshooting, OSN tips, and summary
  sections list the `cl` commands next to the `g++` ones.
- `index.md` (id and en) lists "MinGW-w64 or Visual Studio" as the
  compiler requirement.

### Removed
- Bab 01 w64devkit install method.

### Fixed
- Bab 01 told readers to find MinGW-w64 with `winget search mingw`, which
  does not list the MSYS2 package.

## [1.2.0] - 2026-09-24

### Added
- English translation of the whole book under `book-src/en/` (index, 17
  chapters, 16 solutions pages, 5 mini-projects), built into `book/en/`.
  Filenames match `book-src/id/` so the language switcher maps pages 1:1.
  `book/index.html` is now a language picker.
- `en` entry in `book.json` (language name and subtitle).
- `:lang(en)` callout labels in `style.css` ("Note", "Watch out",
  "Try this").
- Indonesian problem wording column in the English chapter 04
  condition-phrase table.

### Changed
- Exercise and project code stays shared and in Indonesian; code blocks in
  the English prose translate comments only.
- CLAUDE.md documents the bilingual layout.

### Fixed
- Bab 16 OSN pattern table: `kᵈ` corrected to `kⁿ`.
- Bab 05 solutions: digit-processing reference pointed to Bab 03; now
  points to the "Memproses digit" section of Bab 05.
- Bab 13 solutions: overflow note now states that at most 10⁵
  non-adjacent stalls are rented, which is where 10⁵ × 10⁹ comes from.

## [1.1.0] - 2026-09-23

### Added
- "Tips OSN" section in all 17 chapters: judge verdicts and exact-output
  rules, constraint-to-approach tables, type and overflow checks, complexity
  budgets, and the traps specific to each chapter's topic.
- "Latihan bergaya OSN" section in bab 02–17: 48 original problems written
  in OSN statement format (deskripsi, format masukan/keluaran, batasan,
  contoh, penjelasan). None is attributed to a past exam; competition rules
  that change per year are referred to the official announcement rather than
  stated as fact.
- Matching "Latihan bergaya OSN — pembahasan" section on every solutions
  page, each problem covered as cara berpikir, pembahasan, uji, and
  kesalahan umum.
- 95 C++17 files under `book-src/exercises/NN/osn/` (starters) and
  `book-src/exercises/NN/osn/solutions/`, bringing the exercise total to
  296 files. All compile with `g++ -std=c++17 -O2`; the 151 input/output
  pairs printed in the prose were produced by running the code, and the
  formula-based answers were cross-checked against brute force.
- Chapter body expansion across all 17 chapters and the five project pages:
  compiler pipeline and daily workflow (bab 01), deeper line-by-line
  breakdowns, more worked examples and error-message walkthroughs.

### Changed
- Every `exercises/…` and `projects/…` path in the prose is now a link that
  opens the file in a new tab (232 links), styled by a new `.src-link` rule
  in `book-src/assets/style.css`.

## [1.0.0] - 2026-09-22

### Added
- First release. Indonesian-language OSN Informatika preparation book with
  17 chapters in five parts, each chapter carrying "Coba ini" prompts, a
  homework section, and a separate solutions page:
  - Bagian 1 — Dasar pemrograman C++ (bab 01–07): toolchain setup, first
    program, variables and input, branching, loops, functions, arrays and
    `vector`.
  - Bagian 2 — Berpikir komputasional (bab 08–10): decomposition, pattern
    recognition, abstraction, flowcharts and pseudocode, hand tracing and
    step counting with a constraint-to-complexity table.
  - Bagian 3 — Pemecahan masalah (bab 11–13): brute force, greedy,
    dynamic programming.
  - Bagian 4 — Teori bilangan (bab 14–15): modular arithmetic, fast modular
    exponentiation, Fermat's little theorem, GCD/LCM, Euclid and extended
    Euclid.
  - Bagian 5 — Kombinatorika (bab 16–17): sum and product rules,
    complement, inclusion-exclusion, permutations, combinations, Pascal's
    triangle, binomials modulo a prime.
- Five mini-projects, one per part: Statistik Nilai, Flowchart Soal OSN,
  Satu Soal Tiga Pendekatan, Kalkulator Teori Bilangan, Penghitung Susunan.
- 201 runnable C++17 exercise files under `book-src/exercises/` plus
  starter/finished pairs under `book-src/projects/`. Every file compiles
  with `g++ -std=c++17 -O2 -Wall`, except one chapter 02 homework file that
  is deliberately broken as an error-reading exercise.

### Changed
- Callout labels in `book-src/assets/style.css` translated to Indonesian
  ("Catatan", "Perhatian", "Coba ini").
