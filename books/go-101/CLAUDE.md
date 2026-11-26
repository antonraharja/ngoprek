# CLAUDE.md

Guidance for this book's content. The build, formats, and site are described in the repository root `CLAUDE.md`.

## What this is

A Go programming book for new programmers, plus the runnable exercise code that goes with it. The target: a reader who finishes the book can write simple, useful apps on their own (command-line tools, concurrent programs, small web apps and JSON services, tested and built into a `.exe`). Parts 1–6 follow `python-101`, adapted where Go differs (Part 6 covers structs, pointers, composition and interfaces in place of classes and inheritance). Part 7 covers command-line tools (files, flags, errors in depth, testing, time), Part 8 concurrency, Part 9 the web, and Part 10 real apps (JSON APIs and clients, logging, configuration, shipping, structuring a program), ending with the Expense Tracker final project.

```bash
../../book.sh rebuild go-101    # build this book
go run exercises/07/01-hello.go # run an exercise
```

## Content conventions

- **Languages**: English in `en/`, Indonesian in `id/`, with the same filenames in both.
- **Indonesian terms**: keep common technical terms in English, with a hyphen before Indonesian affixes (`di-test`, `lock-nya`): client, quote, test/testing, loop, nested loop, method, module, (standard) library, key, lock, route, path, form, status code, timeout, deadline, fake, release, dependency, environment variable, output (label `Output:`). Keep `fungsi` and `variabel` in Indonesian. Code blocks keep the English comments of the `.go` files.
- **Numbering**: chapters, their exercise folders, and homework all share a zero-padded number. `en/07-hello-world.md`, `exercises/07/`, and the Chapter 7 sidebar entry stay aligned when adding or renumbering.
- **Pedagogy pattern**: each chapter has a "Try this" and "Homework" section, and a separate solutions page that explains the thinking before showing code. Each part ends with a mini-project (`project-*.md` / `projects/`) that uses only concepts taught up to that point.
- **Exercise layout**: `exercises/NN/` holds the worked examples; `exercises/NN/homework/` holds the homework starters; `exercises/NN/homework/solutions/` holds the answers. Each file is its own `package main`, run with `go run <file>`. `go build` and `go vet ./...` do not work across a folder of these files. Examples that need several files or `go test` are folders with their own `go.mod`.
- **Projects**: multi-file projects under `projects/<name>/` have their own `go.mod`.
- **Dependencies**: standard library only. Parts 9–10 use `net/http`, `html/template`, `encoding/json`, `log/slog` and `embed`.
- **Go version**: new `go.mod` files use `go 1.25` (Part 8 uses `sync.WaitGroup.Go`).
- **Project numbering**: a part's main project is `project-NN-*` with NN = part number minus one (`project-06-todo-cli` ends Part 7); extra projects are unnumbered.

## Versioning

`version` holds `1.A.B` (A = major, B = minor; both unbounded positive ints, not capped at 9). Keep `version`, the git tag (prefixed with the book name, for example `go-101/v1.2.3`), and the top `changelog.md` entry in sync on every release; the commit subject convention is a short description ending in `bump to X.Y.Z`.

## Audience note

Readers work on Windows (the setup chapter targets Windows + a Go install); the build runs on Linux. Keep reader-facing setup instructions Windows-oriented and build/dev instructions Linux-oriented.
