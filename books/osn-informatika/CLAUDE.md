# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this is

An Indonesian-language OSN Informatika (Indonesian national informatics
olympiad) preparation book, plus the runnable C++ exercise code that goes
with it. The deliverable is a static HTML site under `book/`, generated from
Markdown in `book-src/`. There is no application to run — content and a small
Python build script are the whole project.

## Commands

```bash
python3 build.py                              # rebuild all languages into book/
python3 build.py --lang id                    # rebuild Indonesian only
python3 build.py --lang en                    # rebuild English only
python3 build.py --pdf                        # rebuild + PDF per language (needs Chrome + gs)
g++ -std=c++17 -O2 -o halo book-src/exercises/02/01-halo.cpp && ./halo
```

Open `book/index.html` in a browser to read the rendered book. There are no
tests, linters, or a package manager.

**Runtime dependencies**: pandoc, Python 3, g++ (C++17), and for `--pdf`:
headless Chrome (any of `google-chrome`, `chromium`, etc.) and Ghostscript
(`gs`) for page number stamping. The PDF build concatenates all chapters into
a single `print.html` and uses Chrome's `--print-to-pdf`, so inline SVG
flowcharts are preserved.

## Build pipeline (build.py)

`build.py` is the entire renderer and is shared verbatim across the book
repos — do not modify it or `book-src/template.html`. Build-time
configuration lives in `book.json` (title, PDF basename, language codes,
subtitle). Understanding the pipeline matters because the page shell is
assembled in Python, not by pandoc:

- The book is bilingual. Source Markdown lives in `book-src/id/`
  (Indonesian, the original) and `book-src/en/` (English translation).
  Each language directory has its own `summary.md` and produces output under
  `book/id/` and `book/en/`. `book/index.html` is a language-picker landing
  page.
- Both language directories use the **same filenames** (the Indonesian
  ones, e.g. `05-perulangan.md` in `en/` too). The language switcher links
  to `../<lang>/<same-name>.html`, so renaming a page in one language
  breaks the switcher. When a page changes in `id/`, update the matching
  page in `en/`.
- **`book-src/{lang}/summary.md`** is the single source of truth for chapter
  order, part grouping, and the sidebar for that language. It is a nested Markdown list;
  `## ` lines become collapsible part sections, list items become chapter
  links, and indented sub-items (the `-solutions.md` pages) become children.
  Editing the table of contents means editing summary.md, not the template.
- Pandoc converts **only the Markdown body** of each chapter to an HTML
  fragment (`--from gfm+definition_lists+fenced_divs+raw_html`). The
  surrounding shell — sidebar, prev/next pager, `<head>` — is injected by
  Python into `book-src/template.html`.
- Solution pages (`*-solutions.md`) are deliberately kept out of the sidebar
  but stay reachable via the in-page link at the end of each chapter and via
  prev/next. When viewing a solution, the sidebar highlights its parent
  chapter.
- Pages listed in summary.md but missing on disk are skipped with a warning
  rather than failing the build (placeholders are allowed).
- `copy_assets()` wipes and recopies `book/assets/` from `book-src/assets/`
  on every build, so the only stylesheet to edit is
  `book-src/assets/style.css` — never `book/assets/style.css` (it is
  overwritten).

### Two custom Markdown preprocessors

Both run inside `build.py`, so they only work through `python3 build.py`:

- **Flowcharts**: a fenced ` ```flowchart ` block is compiled to inline SVG
  (no JS, no external libs). The DSL is one statement per line:
  `N <id> <shape> <row> <col> <text>` where shape is `oval | action |
  decision`, and `E <from> <to> [label=word] [route=back|down]` for edges.
  `|` in node text is a line break. Used in chapter 09 and its solutions
  page.
- **Tables**: every pandoc-generated `<table>` is auto-wrapped in
  `<div class="table-wrap">` (`overflow-x: auto`) so wide tables scroll on
  narrow screens. Do not hand-wrap tables in the Markdown.

### Callouts

Chapters use pandoc fenced divs for styled boxes: `::: note`, `::: warn`,
`::: try-this`, `::: homework` (closed with `:::`). The labels are CSS
`::before` content in style.css: Indonesian by default ("Catatan",
"Perhatian", "Coba ini"), overridden by `:lang(en)` rules for English pages
("Note", "Watch out", "Try this").

## Content conventions

- File and directory names are lowercase (repo directory, source, exercises, projects, and docs such as `readme.md`, `changelog.md`, `version`, `summary.md`). Exception: `CLAUDE.md`, which Claude Code only loads under that name.
- **Numbering**: chapters and their exercise folders share a zero-padded
  number. `book-src/id/05-perulangan.md` ↔ `exercises/05/` ↔ the Bab 05
  sidebar entry. Keep them aligned when adding or renumbering.
- **Pedagogy pattern** (consistent across chapters): each chapter has
  "Coba ini" prompts and a "Pekerjaan rumah" section, plus a *separate*
  solutions page (`*-solutions.md`) that explains the thinking
  ("Cara berpikir") before showing code ("Pembahasan") and ends with
  "Kesalahan umum". Each part ends with a mini-project (`project-*.md` /
  `projects/`) that uses only concepts taught up to that point.
- **Shared code**: `book-src/exercises/` and `book-src/projects/` are
  shared by both languages and stay in Indonesian (comments, identifiers,
  output strings). English pages link to the same files; code blocks inside
  English prose have translated comments only, with identifiers, strings,
  and output identical to the files.
- **Exercise layout**: `book-src/exercises/NN/` holds the worked example
  `.cpp` files; `book-src/exercises/NN/homework/` holds homework starters
  (with `// Tulis kodemu di sini:`); `book-src/exercises/NN/homework/solutions/`
  holds the answers. All are C++17, compiled with
  `g++ -std=c++17 -O2`. Every file must compile and produce the output the
  chapter claims — verify before committing. The single exception is
  `exercises/02/homework/04-perbaiki-error.cpp`, deliberately broken.
- **Judge conventions**: exercise programs read from standard input and
  write only the required answer to standard output — no prompts, no
  decorative text. Debug output goes to `cerr`. Helper timing uses
  `<ctime>`.
- **Correctness claims**: any number printed in the prose (timings, answers,
  counterexamples) must come from actually running the code, not from
  estimation.

## Versioning

`version` holds `1.A.B` (A = major, B = minor; both unbounded positive ints,
not capped at 9). Keep `version`, the git tag, and the top `changelog.md`
entry in sync on every release; the commit subject convention is a short
description ending in `bump to X.Y.Z`.

## Audience note

The readers work on Windows (chapter 01 targets Windows + MinGW-w64 via
winget (WinLibs) or Visual Studio (MSVC), plus an online judge account); the
build runs on Linux. Keep
reader-facing setup instructions Windows-oriented and build/dev instructions
Linux-oriented.
