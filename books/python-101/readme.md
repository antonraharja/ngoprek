# Python 101

A Python 3 programming book for teenagers that ends with a bridge to making games with pygame.

## Folder layout

    en/          English Markdown chapters + summary.md
    id/          Indonesian Markdown chapters + summary.md
    exercises/   Per-chapter runnable .py files and solutions
    projects/    Mini-projects at the end of each part
    book.json    Title, languages, subtitles

The build is described in the repository root `CLAUDE.md`. To build this book, run `./book.sh rebuild python-101` from the repository root.

## Running the exercises

The exercises are plain Python 3 scripts. Each chapter's code lives in a folder numbered to match the chapter (`exercises/07/` is Chapter 7, and so on); inside are the example files, a `homework/` folder, and a `homework/solutions/` folder.

    python3 exercises/07/01-hello.py

See `en/06-setup.md` for how to install Python on Windows 11 or Ubuntu and how the example code is organised.
