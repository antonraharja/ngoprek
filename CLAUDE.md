# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this repo is

Static website for ngoprek.org (learning materials). No package manager, tests, or linter in this repo. `web/` is the document root served by Apache on shared hosting.

Each course tree `web/<book>/` is a copy of `../books/<book>/book/`, the build output of a separate book repo with the same name (`lua-101`, `python-101`, `osn-informatika`). Each book repo has `book-src/` (source), `book.json`, `build.py` (generates `book/`, needs pandoc; `--pdf` also needs Chrome/Chromium), `version`, `changelog.md`, and its own `CLAUDE.md`. Content changes (chapters, sidebar, pager, copy-button script, CSS, PDFs, exercises) belong in the book repo; edits made directly under `web/<book>/` are overwritten by the next rebuild.

## Naming

All file and directory names in this repo and in `../books/` are lowercase, including repo directories and docs (`readme.md`, `changelog.md`, `version`, `summary.md`). Exception: `CLAUDE.md`, which Claude Code only loads under that name. A book's directory name in `../books/` is also its path under `web/`.

## Commands

```
./rebuild.sh                 # build every book in ../books/ and copy into web/
./rebuild.sh lua-101         # build and copy one book (several names allowed)
./rebuild.sh --pdf lua-101   # also regenerate PDFs (passes --pdf to build.py)
./sync.sh                    # deploy web/ to production
```

`rebuild.sh` runs `python3 build.py` in `../books/<book>/`, then `rsync -a --delete ../books/<book>/book/ web/<book>/`. Without `--pdf`, the existing PDFs in `book/` are copied unchanged.

`sync.sh` runs `rsync -avz --delete web/ <target>` (`ngoprek` is an SSH host alias). This publishes to production, including dotfiles (`.htaccess`, `.private/`), and deletes anything in remote `public_html/` not present in `web/`; do not run without explicit user request. Dry run: `rsync -avzn --delete web/ <target>`.

## Layout

- `web/index.html`: standalone landing page with inline CSS, links to each course. Adding a book means adding a link here.
- Courses, each a self-contained tree with its own `assets/style.css` and `assets/print.css` (the stylesheets differ per course):
  - `web/python-101/`, `web/lua-101/`: parallel curricula (same chapter numbering/slugs, projects, and exercise structure; Python vs Lua code).
  - `web/osn-informatika/`: OSN Informatika prep, C++ code (`.cpp`), Indonesian-derived slugs used in both languages.
- Per course:
  - `index.html`: language picker linking `en/` and `id/`, plus `exercises/` and `projects/`.
  - `en/` and `id/`: chapter pages `NN-slug.html`, matching `NN-slug-solutions.html`, `project-*.html`, `index.html`, and `print.html` (single-page book with cover, version/date, TOC; used for the PDF).
  - `exercises/NN/` (chapter number) with `homework/`, `homework/solutions/`, and for OSN also `osn/` and `osn/solutions/`. `projects/<name>/` (Python/Lua projects 04 and 05 have `starter/` and `finished/`).
  - Each directory has a generated `index.html` listing (`dir-listing` / `dir-breadcrumb` / `dir-list` classes); Apache autoindex is not relied on.
  - `ngoprek.org-<course>-en.pdf` / `-id.pdf`: downloadable books at the course root.
- Only inline JS is used (copy-to-clipboard button for `pre` blocks). No external scripts/CDNs.

## Apache config

- `web/.htaccess` sends no-cache headers and 301-redirects the old URLs (`/lua/101/*`, `/python/101/*`, `/osn/informatika/*`, and `/lua/`, `/python/`, `/osn/`) to `/lua-101/`, `/python-101/`, `/osn-informatika/`.
- Course `.htaccess` (from each book's `book-src/.htaccess`) set `mod_expires` caching per MIME type; Python/Lua ones also `AddType text/x-lua .lua` and `text/x-python .py` so sources display in the browser.
- `web/.private/` holds `config.json` (update/download URIs for themes/plugins and a `canary` object) and is blocked from HTTP access with `Deny from all`. Contents are not secret.
