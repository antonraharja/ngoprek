# CLAUDE.md

Guidance for this book's content. The build, formats, and site are described in the repository root `CLAUDE.md`.

## What this is

A Python 3 programming book for teenagers (the author's kids, learning to build games with pygame), plus the runnable exercise code that goes with it.

```bash
../../book.sh rebuild python-101        # build this book
python3 exercises/07/01-hello.py   # run an exercise script
```

## Content conventions

- **Languages**: English in `en/`, Indonesian in `id/`.
- **Numbering**: chapters, their exercise folders, and homework all share a zero-padded number. `en/07-hello-world.md`, `exercises/07/`, and the Chapter 7 sidebar entry stay aligned when adding or renumbering.
- **Pedagogy pattern**: each chapter has a "Try this" and "Homework" section, and a separate solutions page that explains the thinking before showing code. Each part ends with a mini-project (`project-*.md` / `projects/`) that uses only concepts taught up to that point.
- **Exercise layout**: `exercises/NN/` holds the worked example `.py` files; `exercises/NN/homework/` holds the homework starters; `exercises/NN/homework/solutions/` holds the answers. All are plain Python 3, runnable directly with `python3`.
- The book bridges to pygame in Part 7. Earlier parts stay pure Python 3 so exercises run in a stock interpreter.

## Versioning

`version` holds `1.A.B` (A = major, B = minor; both unbounded positive ints, not capped at 9). Keep `version`, the git tag (prefixed with the book name, for example `python-101/v1.2.3`), and the top `changelog.md` entry in sync on every release; the commit subject convention is a short description ending in `bump to X.Y.Z`.

## Audience note

The kids read the book on Windows (the setup chapter targets Windows + a Python install); the build runs on Linux. Keep reader-facing setup instructions Windows-oriented and build/dev instructions Linux-oriented.
