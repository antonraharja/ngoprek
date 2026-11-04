# OSN Informatika

An Indonesian-language book that prepares students for OSN Informatika (the Indonesian national informatics olympiad): computational thinking, problem solving (brute force, greedy, dynamic programming), number theory, combinatorics, and the C++ needed to write it all down.

## Folder layout

    id/          Indonesian Markdown chapters + summary.md
    en/          English translation + summary.md
    exercises/   Per-chapter runnable .cpp files and solutions
    projects/    Mini-projects at the end of each part
    overrides/   Book-specific style.css and book.htaccess
    book.json    Title, languages, PDF name, subtitles

The build is described in the repository root `CLAUDE.md`. To build this book, run `./rebuild.sh osn-informatika` from the repository root.

## Running the exercises

The exercises are plain C++17 files. Each chapter's code lives in a folder numbered to match the chapter (`exercises/05/` is Chapter 5, and so on); inside are the example files, a `homework/` folder, and a `homework/solutions/` folder.

    g++ -std=c++17 -O2 -o hello exercises/02/01-halo.cpp
    ./hello

Programs that read input take it from standard input, judge style:

    ./statistik < projects/01-statistik-nilai/contoh-masukan.txt

`exercises/02/homework/04-perbaiki-error.cpp` is deliberately broken. It is the exercise where the reader fixes three compile errors.

See `id/01-persiapan.md` for how to install a C++ toolchain on Windows and how the example code is organised.
