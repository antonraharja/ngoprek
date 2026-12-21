# CLAUDE.md

Guidance for this book's content. The build, formats, and site are described in the repository root `CLAUDE.md`.

## What this is

A modern C++ (C++20) book for teenagers and first-year college students, plus the runnable exercise code that goes with it. It moves faster than the other 101 books: short chapters, one idea each, 29 chapters in seven parts. The target: a reader who finishes the book can write a small command-line tool split into several files, with a data file, error handling, a CMake build and tests. Part 1 covers setup, the first program and compiler errors, Part 2 values and text, Part 3 decisions and loops, Part 4 functions and collections, Part 5 structs, classes, operators and headers, Part 6 pointers, smart pointers, RAII, moving and debugging, and Part 7 inheritance, templates, errors, files and CMake, ending with the Expense Tracker final project.

```bash
../../book.sh rebuild cpp-101    # build this book
g++ -std=c++20 -Wall -Wextra -pedantic -o /tmp/hello exercises/03/01-hello.cpp   # compile an exercise
```

## Content conventions

- **Languages**: English in `en/`, Indonesian in `id/`, with the same filenames in both.
- **Indonesian terms**: keep common technical terms in English, with a hyphen before Indonesian affixes (`di-compile`, `pointer-nya`): compiler, linker, warning, error, header, pointer, reference, struct, class, object, member, constructor, destructor, template, lambda, iterator, vector, map, set, string, loop, stack, heap, exception, test/testing, library, output (label `Output:`). Keep `fungsi`, `variabel`, `tipe` and `nilai` in Indonesian. Code blocks keep the English comments of the source files.
- **Numbering**: chapters, their exercise folders, and homework all share a zero-padded number. `en/07-strings.md`, `exercises/07/`, and the Chapter 7 sidebar entry stay aligned when adding or renumbering.
- **Pedagogy pattern**: each chapter has a "Try this" and "Homework" section (three problems and one Challenge), and a separate solutions page that explains the thinking before showing code. Chapter 02 has no homework. Each part ends with a project that uses only concepts taught up to that point.
- **Modern C++ first**: `std::string`, `std::vector`, range-based `for`, `std::format`, `std::ranges` algorithms, smart pointers. C arrays, `new`/`delete` and `rand` are mentioned only so readers recognise them. No `using namespace std;`. No C++23 features in code; they appear in notes only. Headers, not modules.
- **Code style**: `snake_case` for functions and variables, `PascalCase` for types, private members end in `_`, four spaces, braces always.
- **Exercise layout**: `exercises/NN/` holds the worked examples; `exercises/NN/homework/` holds the homework starters; `exercises/NN/homework/solutions/` holds the answers. Each `.cpp` file is a complete program with its own `main`. Examples that need several files are folders.
- **Project numbering**: a part's project is `project-NN-*` with NN = part number minus one (`project-06-expense-tracker` ends Part 7).
- **Dependencies**: C++ standard library only.

## Toolchain

- **Standard**: C++20. Every example compiles with `g++ -std=c++20 -Wall -Wextra -pedantic` without warnings, unless a chapter shows an error or warning on purpose.
- **Minimum compiler**: g++ 13, the first with `std::format` (Ubuntu 24.04 and later). Chapter 24 describes where g++ 15 behaves differently (`vector` bounds checks in unoptimised builds).
- **Platform**: Linux, or WSL2 with Ubuntu on Windows 10/11. Readers work in `~/Workspace/cpp`, editing with VS Code. Only step 1 of chapter 02 is Windows-side.
- Outputs and compiler messages shown in pages come from real runs with g++ 15.2 on Ubuntu. Addresses and process numbers are shortened or replaced. Recapture the output when changing an example.

## Versioning

`version` holds `1.A.B` (A = major, B = minor; both unbounded positive ints, not capped at 9). Keep `version`, the git tag (prefixed with the book name, for example `cpp-101/v1.2.3`), and the top `changelog.md` entry in sync on every release; the commit subject convention is a short description ending in `bump to X.Y.Z`.
