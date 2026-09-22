# Belajar OSN Informatika 101

An Indonesian-language book that prepares students for OSN Informatika
(the Indonesian national informatics olympiad): computational thinking,
problem solving (brute force, greedy, dynamic programming), number theory,
combinatorics, and the C++ needed to write it all down.

## Reading the book

Open `book/index.html` in any web browser. The book is a static HTML site;
there is nothing to install on the reader's machine.

## Folder layout

    book-src/id/         Markdown source for every chapter (Indonesian)
    book-src/exercises/  Per-chapter runnable .cpp files and solutions
    book-src/projects/   Mini-projects at the end of each part
    book-src/assets/     Shared stylesheet and print CSS (edit here, not in book/)
    book-src/.htaccess   Apache cache expiry rules, copied to book/ on build
    book/                Rendered HTML site (open book/index.html)
    book/exercises/      Browsable copy of book-src/exercises/ (generated)
    book/projects/       Browsable copy of book-src/projects/ (generated)
    book.json            Book-specific config (title, languages, PDF name, subtitle)
    build.py             Rebuilds book/ from book-src/ (run on Linux)

## Rebuilding the book

The book is rendered with `pandoc`. To rebuild after editing:

    python3 build.py              # rebuild
    python3 build.py --lang id    # same (Indonesian is the only language)
    python3 build.py --pdf        # rebuild + PDF

The build:
- Converts each chapter's Markdown to HTML via pandoc using
  `book-src/template.html` and `book-src/assets/style.css`
- Copies `book-src/exercises/` and `book-src/projects/` into `book/` and
  generates a browsable `index.html` for every subdirectory
- Copies `book-src/.htaccess` to `book/` for Apache cache expiry headers

Requirements on the build machine:

- Python 3
- pandoc
- For `--pdf`: headless Chrome (google-chrome, chromium, or similar) and
  Ghostscript (`gs`) for page number stamping

## Running the exercises

The exercises are plain C++17 files. Each chapter's code lives in a folder
numbered to match the chapter (`exercises/05/` is Chapter 5, and so on);
inside are the example files, a `homework/` folder, and a
`homework/solutions/` folder. Compile and run from a terminal:

    g++ -std=c++17 -O2 -o hello book-src/exercises/02/01-halo.cpp
    ./hello

Programs that read input take it from standard input, judge style:

    ./statistik < book-src/projects/01-statistik-nilai/contoh-masukan.txt

`book-src/exercises/02/homework/04-perbaiki-error.cpp` is deliberately
broken — it is the exercise where the reader fixes three compile errors.

The exercises are also browsable on the web at `book/exercises/` after
running the build. See `book-src/id/01-persiapan.md` for how to install a
C++ toolchain on Windows and how the example code is organised.
