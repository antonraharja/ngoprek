# CLAUDE.md

Guidance for this book's content. The build, formats, and site are described in the repository root `CLAUDE.md`.

## What this is

A Python 3 programming book for teenagers with no programming background (the author's kids, learning to build games with pygame), plus the runnable exercise code that goes with it. Parts 1-6 are plain Python; Part 7 bridges to pygame: drawing, events, movement with delta time (34a), score and text, then images, sound and game states (36), sprites and groups (36a), and the final project.

```bash
../../book.sh rebuild python-101        # build this book
python3 exercises/07/01-hello.py        # run an exercise script
```

## Content conventions

- **Languages**: English in `en/`, Indonesian in `id/`, with the same filenames in both.
- **Indonesian terms**: keep common technical terms in English, with a hyphen before Indonesian affixes (`di-install`, `list-nya`): string, list, dictionary, tuple, loop, nested loop, method, module, library, instance, attribute, file, folder, terminal, error, frame, event, sprite (label `Output:`). Keep `fungsi`, `variabel`, `kelas` and `objek` in Indonesian. Code blocks keep the English comments of the `.py` files.
- **Numbering**: chapters, their exercise folders, and homework all share a zero-padded number. `en/07-hello-world.md`, `exercises/07/`, and the Chapter 7 sidebar entry stay aligned.
- **Split chapters**: a long chapter continues on `NNa-slug.md` (and `NNb-slug.md`), read in order after Chapter NN. Its title is `# NNa. Title`. In `summary.md` it is a child of Chapter NN, after the chapter's solutions page, each page followed by its own solutions page. Chapter NN ends with a line that sends the reader on to NNa, and the last page of a split chapter leads to the next chapter. Each page has its own Try this, Homework and solutions page. Exercise and homework files keep their paths in `exercises/NN/` whichever page uses them; a new file takes the next free number in that folder. Refer to a section on a continuation page as "Chapter NNa".
- **Pedagogy pattern**: each chapter has at least one "Try this" (one small change) and a "Homework" section (Chapter 6, Setup, has no homework), and a separate solutions page. Every solution has "How to think about it", the code, and "Common mistakes". Each part ends with a mini-project (`project-*.md` / `projects/`) that uses only concepts taught up to that point. A Try this never gives away a homework answer.
- **Teaching order**: a page uses only what earlier pages taught. A name, keyword or function used before its chapter needs a one-line explanation where it first appears.
- **Showing output**: what a program prints goes in a separate block after a paragraph `Output:`, not in trailing `# prints` comments. A program that reads input shows the typed lines under `Input:`, then the screen under `Output:`. An example that crashes on purpose shows the real traceback under `Output:`. Outputs come from real runs.
- **Exercise layout**: `exercises/NN/` holds the worked examples; `exercises/NN/homework/` holds the homework starters; `exercises/NN/homework/solutions/` holds the answers. All are plain Python 3, runnable directly. Every file starts with a header comment: chapter and problem, what it does, and a `# Run with: python exercises/NN/...` line. A starter holds the problem text and `# Your code goes here:`, never the answer. Every example file is referenced from its chapter.
- **Project numbering**: a part's main project is `project-NN-*` with NN = part number minus one; a second project in the same part is `project-NNa-*`. Their files are in `projects/NN-*/` and `projects/NNa-*/`.
- **pygame**: Part 7 code runs on pygame-ce 2.5 (the Windows install) and on pygame 2.6 (Ubuntu's `python3-pygame`). Use only API present in both.

## Testing

Plain Python files run from the book root with `python3 -E -s -B <file>` (`-I` would break the sibling imports of the multi-file programs in Chapter 25 and the projects). pygame files can be run headless in a container: `podman run --rm -e SDL_VIDEODRIVER=dummy -e SDL_AUDIODRIVER=dummy -v "$PWD":/book:ro,Z -w /book py101-pg timeout 3 python <file>`, where `py101-pg` is `python:3.14-slim` with `pip install pygame-ce` (the Windows setup). For the Ubuntu setup use `py101-u26` in place of `py101-pg`: `ubuntu:26.04` with `apt install python3-pygame python-is-python3`. Its pygame prints an avx2 RuntimeWarning on import, which is expected. Exit code 124 means the game loop ran until the timeout without an error.

## Versioning

`version` holds `1.A.B` (A = major, B = minor; both unbounded positive ints, not capped at 9). Keep `version`, the git tag (prefixed with the book name, for example `python-101/v1.2.3`), and the top `changelog.md` entry in sync on every release; the commit subject convention is a short description ending in `bump to X.Y.Z`.

## Audience note

Readers work on Windows 11 (PowerShell in the VS Code terminal) or Ubuntu (bash), with VS Code. The build runs on Linux.

- **Python**: on Windows, the Python install manager from python.org (`winget install 9NQ7512CXL7T -e --accept-package-agreements --disable-interactivity`), which provides `python` and `py`. On Ubuntu, the system `python3` plus `python-is-python3`, so `python` works on both and the book writes `python` everywhere.
- **pygame**: Windows `python -m pip install pygame-ce`; Ubuntu `sudo apt install python3-pygame`.
- **Working folder**: `C:\Workspace\Python\` on Windows, `~/Workspace/Python/` on Ubuntu. Every command runs from there; the book does not `cd` into subfolders.
- **Commands that differ**: a command that is the same on both systems is one `bash` block. A command that differs is a pair: a paragraph `Windows:` and its `bash` block, then a paragraph `Ubuntu:` and its `bash` block. The labels are `Windows:` and `Ubuntu:` in every language.
- **Keys**: Ctrl + C stops a program on both systems.
