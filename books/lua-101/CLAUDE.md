# CLAUDE.md

Guidance for this book's content. The build, formats, and site are described in the repository root `CLAUDE.md`.

## What this is

A Lua 5.4 programming book for teenagers (the author's kids, learning to script Roblox), plus the runnable exercise code that goes with it.

```bash
../../book.sh rebuild lua-101       # build this book
lua exercises/07/01-hello.lua  # run an exercise script
```

## Content conventions

- **Languages**: English in `en/`, Indonesian in `id/`.
- **Numbering**: chapters, their exercise folders, and homework all share a zero-padded number. `en/07-hello-world.md`, `exercises/07/`, and the Chapter 7 sidebar entry stay aligned when adding or renumbering.
- **Pedagogy pattern**: each chapter has a "Try this" and "Homework" section, and a separate solutions page that explains the thinking before showing code. Each part ends with a mini-project (`project-*.md` / `projects/`) that uses only concepts taught up to that point.
- **Exercise layout**: `exercises/NN/` holds the worked example `.lua` files; `exercises/NN/homework/` holds the homework starters; `exercises/NN/homework/solutions/` holds the answers. All are plain Lua 5.4, runnable directly with `lua`.
- The book bridges to Roblox/Luau in Part 7. Earlier parts stay pure Lua 5.4 so exercises run in a stock interpreter.

## Versioning

`version` holds `1.A.B` (A = major, B = minor; both unbounded positive ints, not capped at 9). Keep `version`, the git tag (prefixed with the book name, for example `lua-101/v1.2.3`), and the top `changelog.md` entry in sync on every release; the commit subject convention is a short description ending in `bump to X.Y.Z`.

## Audience note

The kids read the book on Windows (the setup chapter targets Windows + a Lua install); the build runs on Linux. Keep reader-facing setup instructions Windows-oriented and build/dev instructions Linux-oriented.
