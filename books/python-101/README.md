# Learning Python 101

A Python 3 programming book for teenagers that ends with a bridge to making games with pygame.

## Reading the book

Open `book/en/index.html` (English) or `book/id/index.html` (Bahasa Indonesia)
in any web browser. `book/index.html` is a language picker. The book is a
static HTML site; there is nothing to install on the reader's machine.

## Folder layout

    book-src/en/         English Markdown chapters + SUMMARY.md
    book-src/id/         Bahasa Indonesia Markdown chapters + SUMMARY.md
    book-src/exercises/  Per-chapter runnable .py files and solutions
    book-src/projects/   Mini-projects at the end of each part
    book-src/assets/     Shared stylesheet and print CSS (edit here, not in book/)
    book-src/.htaccess   Apache cache expiry rules, copied to book/ on build
    book/                Rendered HTML site
    book/en/             Built English pages
    book/id/             Built Indonesian pages
    book/exercises/      Browsable copy of book-src/exercises/ (generated)
    book/projects/       Browsable copy of book-src/projects/ (generated)
    book.json            Book-specific config (title, languages, PDF name, subtitles)
    build.py             Rebuilds book/ from book-src/ (run on Linux)

## Rebuilding the book

The book is rendered with `pandoc`. To rebuild after editing:

    python3 build.py              # rebuild all languages
    python3 build.py --lang en    # rebuild English only
    python3 build.py --lang id    # rebuild Indonesian only
    python3 build.py --pdf        # rebuild all languages + produce PDF per language

The build:
- Converts each chapter's Markdown to HTML via pandoc using
  `book-src/template.html` and `book-src/assets/style.css`
- Copies `book-src/exercises/` and `book-src/projects/` into `book/` and
  generates a browsable `index.html` for every subdirectory
- Copies `book-src/.htaccess` to `book/` for Apache cache expiry headers

Requirements on the build machine:

- Python 3
- pandoc

## Setting up a new book

1. Copy `build.py` and `book-src/template.html` from this repo into the new
   repo as-is. Do not modify them.

2. Create `book.json` in the repo root:

       {
         "title": "Your Book Title",
         "pdf_basename": "your-book-filename",
         "languages": ["en"],
         "lang_names": { "en": "English" },
         "subtitle": { "en": "One-line description of the book." }
       }

   Add entries to `languages`, `lang_names`, and `subtitle` for each
   additional language.

3. Create `book-src/assets/` and copy `style.css` and `print.css` from this
   repo. Edit them only in `book-src/assets/` — the build overwrites
   `book/assets/` on every run.

4. Create `book-src/<lang>/SUMMARY.md` for each language listed in
   `book.json`. The summary file controls chapter order and the sidebar.
   See `book-src/en/SUMMARY.md` in this repo for the format.

5. Add chapter Markdown files referenced by `SUMMARY.md`, then run:

       python3 build.py

## Running the exercises

The exercises are plain Python 3 scripts. Each chapter's code lives in
`book-src/exercises/NN/` numbered to match the chapter (`book-src/exercises/07/`
is Chapter 7); inside are the example files, a `homework/` folder, and a
`homework/solutions/` folder. The reader runs a script from a terminal:

    python3 book-src/exercises/07/01-hello.py

The exercises are also browsable at `book/exercises/` after running the build.
See the setup chapter for how to install Python on Windows and how the example
code is organised.
