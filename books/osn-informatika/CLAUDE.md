# CLAUDE.md

Guidance for this book's content. The build, formats, and site are described in the repository root `CLAUDE.md`.

## What this is

An Indonesian-language OSN Informatika (Indonesian national informatics olympiad) preparation book, plus the runnable C++ exercise code that goes with it.

```bash
../../rebuild.sh osn-informatika                       # build this book
g++ -std=c++17 -O2 -o halo exercises/02/01-halo.cpp && ./halo   # compile and run an exercise
```

## Content conventions

- **Languages**: `id/` is Indonesian, the original; `en/` is the English translation. Both use the same Indonesian filenames (for example `05-perulangan.md` in `en/` too). When a page changes in `id/`, update the matching page in `en/`.
- **Callout labels**: Indonesian by default ("Catatan", "Perhatian", "Coba ini"), with `:lang(en)` rules for English pages ("Note", "Watch out", "Try this"). See `overrides/style.css`.
- **Numbering**: chapters and their exercise folders share a zero-padded number. `id/05-perulangan.md`, `exercises/05/`, and the Bab 05 sidebar entry stay aligned when adding or renumbering.
- **Pedagogy pattern**: each chapter has "Coba ini" prompts and a "Pekerjaan rumah" section, plus a separate solutions page (`*-solutions.md`) that explains the thinking ("Cara berpikir") before showing code ("Pembahasan") and ends with "Kesalahan umum". Each part ends with a mini-project (`project-*.md` / `projects/`) that uses only concepts taught up to that point.
- **Shared code**: `exercises/` and `projects/` are shared by both languages and stay in Indonesian (comments, identifiers, output strings). English pages link to the same files; code blocks inside English prose have translated comments only, with identifiers, strings, and output identical to the files.
- **Exercise layout**: `exercises/NN/` holds the worked example `.cpp` files; `exercises/NN/homework/` holds homework starters (with `// Tulis kodemu di sini:`); `exercises/NN/homework/solutions/` holds the answers. All are C++17, compiled with `g++ -std=c++17 -O2`. Every file must compile and produce the output the chapter claims; verify before committing. The single exception is `exercises/02/homework/04-perbaiki-error.cpp`, deliberately broken.
- **Judge conventions**: exercise programs read from standard input and write only the required answer to standard output, with no prompts or decorative text. Debug output goes to `cerr`. Helper timing uses `<ctime>`.
- **Correctness claims**: any number printed in the prose (timings, answers, counterexamples) must come from actually running the code, not from estimation.

## Versioning

`version` holds `1.A.B` (A = major, B = minor; both unbounded positive ints, not capped at 9). Keep `version`, the git tag (prefixed with the book name, for example `osn-informatika/v1.2.3`), and the top `changelog.md` entry in sync on every release; the commit subject convention is a short description ending in `bump to X.Y.Z`.

## Audience note

The readers work on Windows (chapter 01 targets Windows + MinGW-w64 via winget (WinLibs) or Visual Studio (MSVC), plus an online judge account); the build runs on Linux. Keep reader-facing setup instructions Windows-oriented and build/dev instructions Linux-oriented.
