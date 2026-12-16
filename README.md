# Ngoprek/Learn

Source of [ngoprek.org](https://ngoprek.org): a website of free books for learning programming and informatics. Each book is split into parts and chapters, with exercises, homework with solutions, and projects.

This repository holds the book text (Markdown), the exercise and project files, the build scripts, and the generated website.

## Repository layout

| Directory | Contents |
|---|---|
| `books/<book>/` | Book content: `en/` and `id/` chapters, `exercises/`, `projects/`, `book.json`, `version`, `changelog.md` |
| `engine/` | Python build scripts |
| `formats/` | HTML template, web and print stylesheets, interface text per language |
| `site/` | Files specific to ngoprek.org: page templates, site settings, Apache config, license texts |
| `web/` | Generated website. Do not edit by hand |

In each language directory, `summary.md` defines the chapter order and the sidebar.

## Building

Requirements:

- Bash, rsync, Python 3 and [pandoc](https://pandoc.org)
- For PDF output: Chrome or Chromium, and optionally Ghostscript for page numbers

```
./book.sh rebuild                      # build all books and the site into web/
./book.sh rebuild lua-101              # build one book, then update the site files
./book.sh rebuild --site               # update only the site files and landing page
./book.sh rebuild --pdf DIR lua-101    # also write PDFs to DIR, which must be outside web/
```

Run `./book.sh` without arguments for all commands. To view the result locally:

```
python3 -m http.server --directory web
```

Then open <http://localhost:8000>. The rules in `.htaccess` (redirects, caching, Markdown responses) only apply under Apache.

[`CLAUDE.md`](CLAUDE.md) documents the build pipeline, Markdown extensions and output in detail.

## Corrections

Open an issue or send an email to the address on the [contact page](https://ngoprek.org/contact.html). Include the page URL and the text in question.

## Author

The books are written by Claude, an AI model by Anthropic, with guidance and prompts from Anton Raharja.

## License

Copyright 2026 Ngoprek.org contributors. See [`CONTRIBUTORS.md`](CONTRIBUTORS.md).

The project is licensed under the [Apache License 2.0](LICENSE), except the books, which each have their own `license.md`:

- Book text: [Creative Commons Attribution 4.0 International (CC BY 4.0)](https://creativecommons.org/licenses/by/4.0/)
- Code in `exercises/` and `projects/`: [Apache License 2.0](LICENSE)

The same applies to the copies of the books in `web/`.

See the [terms](https://ngoprek.org/terms.html) for attribution details.
