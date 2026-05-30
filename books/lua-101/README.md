# Learning Lua Book 101

A Lua 5.4 book for teenagers that ends with a bridge to Roblox scripting.

## Reading the book

Open `book/index.html` in any web browser. The book is a static HTML site;
there is nothing to install on the reader's machine.

## Folder layout

    book-src/        Markdown source for every chapter
    book/            Rendered HTML site (open book/index.html)
    exercises/       Per-chapter runnable .lua files and solutions
    projects/        Mini-projects at the end of each part
    build.py         Rebuilds book/ from book-src/ (run on Linux)

## Rebuilding the book

The book is rendered with `pandoc`. To rebuild after editing:

    python3 build.py

The script reads `book-src/SUMMARY.md` to determine chapter order, then
runs pandoc for each chapter using the template in `book-src/template.html`
and the stylesheet in `book-src/assets/style.css`.

Requirements on the build machine:

- Python 3
- pandoc

## Running the exercises

The exercises are plain Lua 5.4 scripts. The reader runs them from a
terminal:

    lua exercises/01/01-hello.lua

See `book-src/00-setup.md` for how to install Lua on Windows.
