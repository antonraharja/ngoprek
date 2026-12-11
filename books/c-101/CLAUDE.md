# CLAUDE.md

Guidance for this book's content. The build, formats, and site are described in the repository root `CLAUDE.md`.

## What this is

A C programming book for new programmers, plus the runnable exercise code that goes with it. The target: a reader who finishes the book can write small command-line tools in C on their own. Parts 1–4 follow `go-101` and `python-101`, adapted where C differs. Part 5 covers functions, arrays, scope and splitting code into header and source files, Part 6 pointers and memory (`malloc`/`free`, finding memory bugs), Part 7 structs, `enum`/`typedef`/`union`, linked lists and module design, and Part 8 command-line tools (files, arguments, error handling, testing, `make`), ending with the To-do Tool final project.

```bash
../../book.sh rebuild c-101    # build this book
gcc -std=c17 -Wall -Wextra -pedantic -o /tmp/hello exercises/07/01-hello.c   # compile an exercise
```

## Content conventions

- **Languages**: English in `en/`, Indonesian in `id/`, with the same filenames in both.
- **Indonesian terms**: keep common technical terms in English, with a hyphen before Indonesian affixes (`di-compile`, `pointer-nya`): compiler, warning, error, header, pointer, struct, array, string, loop, nested loop, linked list, library, test/testing, output (label `Output:`). Keep `fungsi` and `variabel` in Indonesian. Code blocks keep the English comments of the `.c` files.
- **Numbering**: chapters, their exercise folders, and homework all share a zero-padded number. `en/07-hello-world.md`, `exercises/07/`, and the Chapter 7 sidebar entry stay aligned when adding or renumbering.
- **Pedagogy pattern**: each chapter has a "Try this" and "Homework" section, and a separate solutions page that explains the thinking before showing code. Each part ends with a mini-project (`project-*.md` / `projects/`) that uses only concepts taught up to that point.
- **Exercise layout**: `exercises/NN/` holds the worked examples; `exercises/NN/homework/` holds the homework starters; `exercises/NN/homework/solutions/` holds the answers. Each `.c` file is a complete program with its own `main`. Examples that need several files are folders.
- **Projects**: multi-file projects under `projects/<name>/`.
- **Dependencies**: C standard library only.
- **Project numbering**: a part's main project is `project-NN-*` with NN = part number minus one (`project-07-todo-cli` ends Part 8); extra projects are unnumbered.

## Toolchain

- **Standard**: C17. Every example compiles with `gcc -std=c17 -Wall -Wextra -pedantic` without warnings, unless a chapter shows a warning on purpose.
- **Platform**: WSL2 with Ubuntu on Windows 10/11 (`wsl --install`), packages from `sudo apt install build-essential` (GCC, make). Readers work in `~/c-work` in the Ubuntu terminal, editing with VS Code and its WSL extension (`code .`).
- **Commands**: compile with `gcc -std=c17 -Wall -Wextra -pedantic -o <name> exercises/NN/<file>.c` (`-lm` at the end when `<math.h>` is used), run with `./<name>`. End of keyboard input is Ctrl+D.
- Outputs and compiler messages shown in pages come from real runs with GCC and glibc on Ubuntu, captured with `LC_ALL=C`.

## Versioning

`version` holds `1.A.B` (A = major, B = minor; both unbounded positive ints, not capped at 9). Keep `version`, the git tag (prefixed with the book name, for example `c-101/v1.2.3`), and the top `changelog.md` entry in sync on every release; the commit subject convention is a short description ending in `bump to X.Y.Z`.

## Audience note

Readers use Windows and do all C work inside WSL2 Ubuntu; the build also runs on Linux. Only the WSL2 install steps in chapter 06 are Windows-side.
