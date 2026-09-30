# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this repo is

Static website for ngoprek.org (learning materials). No build system, package manager, tests, or linter in this repo. `web/` is the document root served by Apache on shared hosting.

The course trees under `web/` are copies of build output from separate book repos in `../books/`:

| `web/` path | Source repo | Copied from |
|---|---|---|
| `web/lua/101/` | `../books/Lua-101/` | `../books/Lua-101/book/` |
| `web/python/101/` | `../books/Python-101/` | `../books/Python-101/book/` |
| `web/osn/informatika/` | `../books/OSN-Informatika/` | `../books/OSN-Informatika/book/` |

Each book repo has `book-src/` (source), `book.json`, `build.py` (generates `book/`), `VERSION`, `CHANGELOG.md`, and its own `CLAUDE.md`. Content changes (chapters, sidebar, pager, copy-button script, CSS, PDFs, exercises) belong in the book repo; edits made directly under `web/<course>/` are overwritten on the next copy. Compare with `diff -rq ../books/<Book>/book web/<course>`.

## Deploy

```
./sync.sh
```

Runs `rsync -avz --delete web/ <target>` (`ngoprek` is an SSH host alias). This publishes to production, including dotfiles (`.htaccess`, `.private/`), and deletes anything in remote `public_html/` not present in `web/`; do not run without explicit user request.

## Layout

- `web/index.html`, `web/python/index.html`: standalone landing pages with inline CSS.
- Courses, each a self-contained tree with its own `assets/style.css` and `assets/print.css` (the stylesheets differ per course):
  - `web/python/101/`, `web/lua/101/`: parallel curricula (same chapter numbering/slugs, projects, and exercise structure; Python vs Lua code).
  - `web/osn/informatika/`: OSN Informatika prep, C++ code (`.cpp`), Indonesian-derived slugs used in both languages.
- Per course:
  - `index.html`: language picker linking `en/` and `id/`, plus `exercises/` and `projects/`.
  - `en/` and `id/`: chapter pages `NN-slug.html`, matching `NN-slug-solutions.html`, `project-*.html`, `index.html`, and `print.html` (single-page book with cover, version/date, TOC; used for the PDF). `en/` and `id/` use identical filenames; keep them in sync when adding/renaming pages.
  - `exercises/NN/` (chapter number) with `homework/`, `homework/solutions/`, and for OSN also `osn/` and `osn/solutions/`. `projects/<name>/` (Python/Lua projects 04 and 05 have `starter/` and `finished/`).
  - Each directory has a generated `index.html` listing (`dir-listing` / `dir-breadcrumb` / `dir-list` classes) since Apache autoindex is not relied on. Adding or removing a source file requires updating that directory's `index.html`.
  - Chapter pages link source files with `<a class="src-link" href="../exercises/..." target="_blank">`.
  - `ngoprek.org-<course>-en.pdf` / `-id.pdf`: downloadable books at the course root.
- Every chapter page contains the same sidebar nav (`<details class="nav-section">` groups, `class="current"` on the active link) and a `nav.pager` with prev/next. Adding, removing, or renaming a chapter means updating the sidebar in every page of that language, the neighbouring pagers, `index.html`, and `print.html`.
- Only inline JS is used (copy-to-clipboard button for `pre` blocks, duplicated at the bottom of each page). No external scripts/CDNs.

## Apache config

- Top-level and section `.htaccess` (`web/`, `web/python/`, `web/lua/`, `web/osn/`) send no-cache headers.
- Course `.htaccess` (`python/101`, `lua/101`, `osn/informatika`) set `mod_expires` caching per MIME type; Python/Lua ones also `AddType text/x-lua .lua` and `text/x-python .py` so sources display in the browser.
- `web/.private/` holds `config.json` (update/download URIs for themes/plugins and a `canary` object) and is blocked from HTTP access with `Deny from all`. Contents are not secret.
