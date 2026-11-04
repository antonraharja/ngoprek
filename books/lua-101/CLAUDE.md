# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this is

A Lua 5.4 programming book for teenagers (the author's kids, learning to
script Roblox), plus the runnable exercise code that goes with it. The
deliverable is a static HTML site under `book/`, generated from Markdown in
`book-src/`. There is no application to run — content and a small Python
build script are the whole project.

## Commands

```bash
python3 build.py                         # rebuild all languages into book/
python3 build.py --lang en               # rebuild English only
python3 build.py --lang id               # rebuild Indonesian only
python3 build.py --pdf                   # rebuild all languages + PDF per language (needs Chrome + gs)
lua book-src/exercises/07/01-hello.lua   # run an exercise script (Lua 5.4)
```

Open `book/index.html` in a browser to read the rendered book. There are no
tests, linters, or a package manager.

**Runtime dependencies**: pandoc, Python 3, and for `--pdf`: headless Chrome
(any of `google-chrome`, `chromium`, etc.) and Ghostscript (`gs`) for page
number stamping. The PDF build concatenates all chapters into a single
`print.html` and uses Chrome's `--print-to-pdf`, so inline SVG flowcharts
are preserved.

## Build pipeline (build.py)

`build.py` is the entire renderer. Build-time configuration lives in
`book.json` (title, PDF basename, supported language codes, per-language
subtitles). Understanding the pipeline matters because the page shell is
assembled in Python, not by pandoc:

- The book is bilingual. Source Markdown lives in `book-src/en/` (English)
  and `book-src/id/` (Indonesian). Each language directory has its own
  `summary.md` and produces output under `book/en/` and `book/id/`
  respectively. `book/index.html` is a language-picker landing page.
- **`book-src/{lang}/summary.md`** is the single source of truth for chapter
  order, part grouping, and the sidebar for that language. It is a nested
  Markdown list; `## ` lines become collapsible part sections, list items
  become chapter links, and indented sub-items (the `-solutions.md` pages)
  become children. Editing the table of contents means editing summary.md,
  not the template.
- Pandoc converts **only the Markdown body** of each chapter to an HTML
  fragment (`--from gfm+definition_lists+fenced_divs+raw_html`). The
  surrounding shell — sidebar, prev/next pager, `<head>` — is injected by
  Python into `book-src/template.html`, which uses `$title$`, `$sidebar$`,
  `$body$`, and pandoc-style `$if(prev_url)$…$endif$` placeholders. This
  split exists because pandoc HTML-escapes template variables, which would
  mangle the raw sidebar HTML.
- Solution pages (`*-solutions.md`) are deliberately kept out of the
  sidebar (`is_solution`) but stay reachable via the in-page link at the
  end of each chapter and via prev/next. When viewing a solution, the
  sidebar highlights its parent chapter (`highlight_href_for`).
- Pages listed in summary.md but missing on disk are skipped with a
  warning rather than failing the build (placeholders are allowed).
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
  `|` in node text is a line break. See `render_flowchart` and the
  `FC_*` layout constants.
- **Tables**: every pandoc-generated `<table>` is auto-wrapped in
  `<div class="table-wrap">` (`overflow-x: auto`) so wide tables scroll on
  narrow screens. Do not hand-wrap tables in the Markdown.

### Callouts

Chapters use pandoc fenced divs for styled boxes: `::: note`, `::: warn`,
`::: try-this`, `::: homework` (closed with `:::`). The labels ("Note",
"Watch out", "Try this") are CSS `::before` content in style.css.

## Content conventions

- File and directory names are lowercase (repo directory, source, exercises, projects, and docs such as `readme.md`, `changelog.md`, `version`, `summary.md`). Exception: `CLAUDE.md`, which Claude Code only loads under that name.
- **Numbering**: chapters, their exercise folders, and homework all share a
  zero-padded number. `book-src/07-hello-world.md` ↔ `exercises/07/` ↔ the
  Chapter 7 sidebar entry. Keep them aligned when adding or renumbering.
- **Pedagogy pattern** (consistent across chapters): each chapter has a
  "Try this" and "Homework" section, and a *separate* solutions page that
  explains the thinking before showing code. Each part ends with a
  mini-project (`project-*.md` / `projects/`) that uses only concepts
  taught up to that point.
- **Exercise layout**: `book-src/exercises/NN/` holds the worked example
  `.lua` files; `book-src/exercises/NN/homework/` holds the homework
  starters; and `book-src/exercises/NN/homework/solutions/` holds the
  answers. All are plain Lua 5.4, runnable directly with `lua`.
  `build.py` copies `book-src/exercises/` and `book-src/projects/` into
  `book/` on each build and generates browsable `index.html` listings.
- The book bridges to Roblox/Luau in Part 7 — earlier parts stay pure Lua
  5.4 so exercises run in a stock interpreter.

## Versioning

`version` holds `1.A.B` (A = major, B = minor; both unbounded positive
ints, not capped at 9). Keep `version`, the git tag, and the top
`changelog.md` entry in sync on every release; the commit subject convention
is a short description ending in `bump to X.Y.Z`.

## Audience note

The kids read the book on Windows (the setup chapter targets Windows + a
Lua install); the build runs on Linux. Keep reader-facing setup instructions
Windows-oriented and build/dev instructions Linux-oriented.
