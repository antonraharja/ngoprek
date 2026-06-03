# Learning Python 101

A Python 3 programming book for teenagers that ends with a bridge to making games with pygame.

## Reading the book

Open `book/index.html` in any web browser. The book is a static HTML site;
there is nothing to install on the reader's machine.

## Folder layout

    book-src/        Markdown source for every chapter
    book/            Rendered HTML site (open book/index.html)
    exercises/       Per-chapter runnable .py files and solutions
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

The exercises are plain Python 3 scripts. Each chapter's code lives in a
folder numbered to match the chapter (`exercises/07/` is Chapter 7, and
so on); inside are the example files, a `homework/` folder, and a
`homework/solutions/` folder. The reader runs a script from a terminal:

    python exercises/07/01-hello.py

See `book-src/06-setup.md` for how to install Python on Windows and how the
example code is organised.
