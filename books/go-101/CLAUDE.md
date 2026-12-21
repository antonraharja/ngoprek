# CLAUDE.md

Guidance for this book's content. The build, formats, and site are described in the repository root `CLAUDE.md`.

## What this is

A Go programming book for new programmers, plus the runnable exercise code that goes with it. The target: a reader who finishes the book can write simple, useful apps on their own (command-line tools, concurrent programs, small web apps and JSON services, tested and built into a program file, `.exe` on Windows). Parts 1–6 follow `python-101`, adapted where Go differs (Part 6 covers structs, pointers, composition and interfaces in place of classes and inheritance). Part 7 covers command-line tools (files, flags, errors in depth, testing, time), Part 8 concurrency, Part 9 the web, and Part 10 real apps (JSON APIs and clients, logging, configuration, shipping, structuring a program), ending with the Expense Tracker final project.

```bash
../../book.sh rebuild go-101    # build this book
go run exercises/07/01-hello.go # run an exercise
```

## Content conventions

- **Languages**: English in `en/`, Indonesian in `id/`, with the same filenames in both.
- **Indonesian terms**: keep common technical terms in English, with a hyphen before Indonesian affixes (`di-test`, `lock-nya`): client, quote, test/testing, loop, nested loop, method, module, (standard) library, key, lock, route, path, form, status code, timeout, deadline, fake, release, dependency, environment variable, output (label `Output:`). Keep `fungsi` and `variabel` in Indonesian. Code blocks keep the English comments of the `.go` files.
- **Numbering**: chapters, their exercise folders, and homework all share a zero-padded number. `en/07-hello-world.md`, `exercises/07/`, and the Chapter 7 sidebar entry stay aligned when adding or renumbering.
- **Split chapters**: a long chapter continues on `NNa-slug.md` (and `NNb-slug.md`), read in order after Chapter NN. Its title is `# NNa. Title`. In `summary.md` it is a child of Chapter NN, after the chapter's solutions page, each page followed by its own solutions page. Chapter NN ends with a line that sends the reader on to NNa, and the last page of a split chapter leads to the next chapter. Each page has its own Try this, Homework and solutions page. Exercise and homework files keep their paths in `exercises/NN/` whichever page uses them; a new file takes the next free number in that folder. Refer to a section on a continuation page as "Chapter NNa".
- **Pedagogy pattern**: each chapter has a "Try this" and "Homework" section, and a separate solutions page that explains the thinking before showing code. Each part ends with a mini-project (`project-*.md` / `projects/`) that uses only concepts taught up to that point.
- **Exercise layout**: `exercises/NN/` holds the worked examples; `exercises/NN/homework/` holds the homework starters; `exercises/NN/homework/solutions/` holds the answers. Each file is its own `package main`, run with `go run <file>`. `go build` and `go vet ./...` do not work across a folder of these files. Examples that need several files or `go test` are folders with their own `go.mod`.
- **Projects**: multi-file projects under `projects/<name>/` have their own `go.mod`.
- **Dependencies**: standard library only. Parts 9–10 use `net/http`, `html/template`, `encoding/json`, `log/slog` and `embed`.
- **Go version**: new `go.mod` files use `go 1.25` (Part 8 uses `sync.WaitGroup.Go`).
- **Project numbering**: a part's main project is `project-NN-*` with NN = part number minus one (`project-06-todo-cli` ends Part 7); extra projects are unnumbered.

## Versioning

`version` holds `1.A.B` (A = major, B = minor; both unbounded positive ints, not capped at 9). Keep `version`, the git tag (prefixed with the book name, for example `go-101/v1.2.3`), and the top `changelog.md` entry in sync on every release; the commit subject convention is a short description ending in `bump to X.Y.Z`.

## Audience note

Readers work on Windows 11 (PowerShell, as it comes with Windows) or Ubuntu (the terminal's bash), with Go 1.25 or newer and VS Code. The build runs on Linux.

- **Working folder**: `C:\Workspace\Go\` on Windows, `~/Workspace/Go/` on Ubuntu. Every command runs from there unless the page says to `cd` into a module folder.
- **Commands that differ**: a command that is the same on both systems (`go run`, `go test`, `go build` without an output name) is one `bash` block. A command that differs (`curl.exe` / `curl`, `.\todo.exe` / `./todo`, `$env:NAME = "x"` / `export NAME=x`, `$LASTEXITCODE` / `echo $?`, `Get-Content` / `cat`, backslash paths) is a pair: a paragraph `Windows:` and its `bash` block, then a paragraph `Ubuntu:` and its `bash` block. The labels are `Windows:` and `Ubuntu:` in every language. If the output is the same, one `Output:` block follows the pair. If it differs, each block of the pair is followed by its own `Output:`.
- **Keys**: end of input is Ctrl + Z then Enter on Windows and Ctrl + D on Ubuntu. Ctrl + C stops a program on both.
