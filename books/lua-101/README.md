# Learning Lua Book 101

A Lua 5.4 book for teenagers that ends with a bridge to Roblox scripting.

## Reading the book

Open `book/index.html` in any web browser. The book is a static HTML site;
there is nothing to install on the reader's machine.

## Folder layout

    book-src/            Markdown source for every chapter
    book-src/exercises/  Per-chapter runnable .lua files and solutions
    book-src/projects/   Mini-projects at the end of each part
    book-src/assets/     Shared stylesheet and print CSS (edit here, not in book/)
    book-src/.htaccess   Apache cache expiry rules, copied to book/ on build
    book/                Rendered HTML site (open book/index.html)
    book/exercises/      Browsable copy of book-src/exercises/ (generated)
    book/projects/       Browsable copy of book-src/projects/ (generated)
    book.json            Book-specific config (title, languages, PDF name, subtitles)
    build.py             Rebuilds book/ from book-src/ (run on Linux)

## Rebuilding the book

The book is rendered with `pandoc`. To rebuild after editing:

    python3 build.py              # rebuild all languages
    python3 build.py --lang en    # rebuild English only
    python3 build.py --lang id    # rebuild Indonesian only
    python3 build.py --pdf        # rebuild all languages + PDF per language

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

   Add more entries to `languages` and `lang_names` for each additional
   language, and add a matching entry to `subtitle` for each.

3. Create `book-src/assets/` and copy `style.css` and `print.css` from this
   repo. These are the shared theme files; edit them in the source repo and
   copy them across to keep all books in sync.

4. Create `book-src/template.html` (already copied in step 1).

5. Create `book-src/<lang>/SUMMARY.md` for each language listed in
   `book.json`. The summary file controls chapter order and the sidebar.
   See `book-src/en/SUMMARY.md` in this repo for the format.

6. Add chapter Markdown files referenced by `SUMMARY.md`, then run:

       python3 build.py

## Running the exercises

The exercises are plain Lua 5.4 scripts. Each chapter's code lives in a
folder numbered to match the chapter (`exercises/07/` is Chapter 7, and
so on); inside are the example files, a `homework/` folder, and a
`homework/solutions/` folder. The reader runs a script from a terminal:

    lua book-src/exercises/07/01-hello.lua

The exercises are also browsable on the web at `book/exercises/` after
running the build. See `book-src/06-setup.md` for how to install Lua on
Windows and how the example code is organised.
