# CLAUDE.md

Guidance for this book's content. The build, formats, and site are described in the repository root `CLAUDE.md`.

## What this is

A Go programming book for new programmers, building toward web servers with the standard library, plus the runnable exercise code that goes with it. The outline follows `python-101`, adapted where Go differs: Part 6 covers structs, pointers, composition and interfaces in place of classes and inheritance, and Part 7 bridges to the web in place of pygame.

```bash
../../book.sh rebuild go-101    # build this book
go run exercises/07/01-hello.go # run an exercise
```

## Content conventions

- **Languages**: English in `en/`, Indonesian in `id/`, with the same filenames in both.
- **Numbering**: chapters, their exercise folders, and homework all share a zero-padded number. `en/07-hello-world.md`, `exercises/07/`, and the Chapter 7 sidebar entry stay aligned when adding or renumbering.
- **Pedagogy pattern**: each chapter has a "Try this" and "Homework" section, and a separate solutions page that explains the thinking before showing code. Each part ends with a mini-project (`project-*.md` / `projects/`) that uses only concepts taught up to that point.
- **Exercise layout**: `exercises/NN/` holds the worked examples; `exercises/NN/homework/` holds the homework starters; `exercises/NN/homework/solutions/` holds the answers. Each file is its own `package main`, run with `go run <file>`. `go build` and `go vet ./...` do not work across a folder of these files.
- **Projects**: multi-file projects under `projects/<name>/` have their own `go.mod`.
- **Dependencies**: standard library only. Part 7 uses `net/http`, `html/template` and `encoding/json`.

## Versioning

`version` holds `1.A.B` (A = major, B = minor; both unbounded positive ints, not capped at 9). Keep `version`, the git tag (prefixed with the book name, for example `go-101/v1.2.3`), and the top `changelog.md` entry in sync on every release; the commit subject convention is a short description ending in `bump to X.Y.Z`.

## Audience note

Readers work on Windows (the setup chapter targets Windows + a Go install); the build runs on Linux. Keep reader-facing setup instructions Windows-oriented and build/dev instructions Linux-oriented.
