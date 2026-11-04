# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this is

A Python 3 programming book for teenagers (the author's kids, learning to
build games with pygame), plus the runnable exercise code that goes with it. The
deliverable is a static HTML site under `book/`, generated from Markdown in
`book-src/`. There is no application to run — content and a small Python
build script are the whole project.

The book exists in two languages: English (`en`) and Bahasa Indonesia (`id`).
Each language has its own Markdown source tree under `book-src/<lang>/` and its
own `summary.md`. Configuration (title, languages list, PDF name, per-language
subtitles) lives in `book.json`.

## Commands

```bash
python3 build.py               # rebuild all languages into book/
python3 build.py --lang en     # rebuild English only
python3 build.py --lang id     # rebuild Indonesian (Bahasa Indonesia) only
python3 build.py --pdf         # rebuild all languages + produce book/learning-python-101.pdf (needs Chrome + optional gs)
python3 book-src/exercises/07/01-hello.py   # run an exercise script (Python 3)
```

Open `book/en/index.html` (or `book/id/index.html`) in a browser to read a
rendered language. `book/index.html` is a language picker. There are no tests,
linters, or a package manager.

`book/` is committed to the repository. Run `python3 build.py` and stage
`book/` whenever chapter content changes.

## Build pipeline (build.py)

`build.py` is the entire renderer. Understanding its flow matters because
the page shell is assembled in Python, not by pandoc:

- **`book-src/<lang>/summary.md`** (one per language) is the single source of
  truth for chapter order, part grouping, and the sidebar for that language. It
  is a nested Markdown list; `## ` lines become collapsible `<details>` part
  sections, list items become chapter links, and indented sub-items (the
  `-solutions.md` pages) become children. Editing the table of contents means
  editing the language's `summary.md`, not the template.
- Pandoc converts **only the Markdown body** of each chapter to an HTML
  fragment (`--from gfm+definition_lists+fenced_divs+raw_html`). The
  surrounding shell — sidebar, prev/next pager, `<head>` — is injected by
  Python into `book-src/template.html`, which uses `$title$`, `$sidebar$`,
  `$body$`, and pandoc-style `$if(prev_url)$…$endif$` placeholders. This
  split exists because pandoc HTML-escapes template variables, which would
  mangle the raw sidebar HTML.
- Solution pages (`*-solutions.md`) are excluded from the sidebar
  (`is_solution`) but stay reachable via the in-page link at the end of each
  chapter and via prev/next. When viewing a solution, the sidebar highlights
  its parent chapter (`highlight_href_for`).
- Pages listed in summary.md but missing on disk are skipped with a
  warning rather than failing the build (placeholders are allowed).
- `copy_assets()` wipes and recopies `book/assets/` from `book-src/assets/`
  on every build, so the only stylesheet to edit is
  `book-src/assets/style.css` — never `book/assets/style.css` (it is
  overwritten). `book-src/assets/print.css` is used only by the PDF build.

### Two custom Markdown preprocessors

Both run inside `build.py`, so they only work through `python3 build.py`:

- **Flowcharts**: a fenced ` ```flowchart ` block is compiled to inline SVG
  (no JS, no external libs). DSL — one statement per line:
  - `N <id> <shape> <row> <col> <text>` — shape is `oval | action | decision`;
    `|` in text is a line break; row/col are integers that place the node on a
    grid.
  - `E <from> <to> [label=word] [route=back|down]` — edge between node ids.
  See `render_flowchart` and the `FC_*` layout constants in build.py.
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
- **Exercise layout**: `book-src/exercises/NN/` holds the worked example `.py`
  files; `book-src/exercises/NN/homework/` holds the homework starters; and
  `book-src/exercises/NN/homework/solutions/` holds the answers. All are plain
  Python 3, runnable directly with `python3`. The build copies these into
  `book/exercises/` and generates a browsable `index.html` per subdirectory.
- The book bridges to pygame in Part 7 — earlier parts stay pure Python 3
  so exercises run in a stock Python interpreter.

## Versioning

`version` holds `1.A.B` (A = major, B = minor; both unbounded positive
ints, not capped at 9). Keep `version`, the git tag, and the top
`changelog.md` entry in sync on every release; the commit subject convention
is a short description ending in `bump to X.Y.Z`.

## Audience note

The kids read the book on Windows (the setup chapter targets Windows + a
Python install); the build runs on Linux. Keep reader-facing setup instructions
Windows-oriented and build/dev instructions Linux-oriented.
