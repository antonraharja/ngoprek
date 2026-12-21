# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.1.10] - 2026-12-21

### Fixed

- The last page of each split chapter (21a, 29a, 31a, 33a, 34a, 35a, 39a, 46a,
  47b, 48a) ends with a link to the next chapter or project.
- Output blocks: two lines printed by separate `Println` calls were shown as one
  (Chapter 40 solutions, Guestbook project); the 35a solutions show
  `due_test.go:36`; Chapter 38 shows `Found 2 data race(s)` and says the count
  can differ between runs.
- Chapter 47: the `-h` output follows the command that prints it.
- Commands that ran from the wrong folder: Chapter 34 returns to the working
  folder after the failing-test section, Chapter 34a goes into
  `03-testing-errors` and back, the Text Adventure and Inventory projects use
  `cd ../starter` and `cd ../finished`.
- Code shown on a page matches the file it names: Chapter 13 random comments,
  `strings.Repeat("ab", 3)` in `exercises/14/02-case-and-repeat.go`, the
  sharing and remove examples in `exercises/22/03-sharing.go`.
- References to topics on continuation pages name the page: function literals
  (31a), `flag.Duration` (35a), select on a context (39a, duplicate finder
  starter), time limits (47a), the items server (45a, 45b).
- Header comments of the examples and homework used on 21a, 35a, 39a, 45a,
  45b and 46 name their page; the Ubuntu `curl` form is given next to
  `curl.exe` in two homework files.
- Chapter 45b solutions name the code as `input.By < 1`.
- Chapter 43: the text says the Output blocks show only the heading and the
  list.
- Chapter 38 solutions use the new title of Chapter 39.
- Chapter 33 intro: Chapter 33 answers the first two questions and starts on
  the third.
- Setup: the code starts at Chapter 7 because Part 1 is on paper and Chapter 6
  is setup. Chapter 7 writes "Chapter 8".
- Homework 29a age error: "an age field, an int".

### Changed

- 21a PIN check: the error is "PIN must be a number", and Common mistakes notes
  that `strconv.Atoi` accepts a leading `+` or `-`.
- 35a typing timer solution handles the `ReadString` error.
- Chapter 36 refers to Chapter 31a for function literals in place of teaching
  them again.
- Chapter 46a: request times differ between runs and computers.

### Added

- Try this in Chapter 23 and in Chapter 35a.

## [1.1.9] - 2026-12-21

### Changed

- Chapter 36: the explanation of `.Round` is shortened to a reference to
  Chapter 35a, which teaches it.

## [1.1.8] - 2026-12-21

### Changed

- Long chapters continue on pages read in order after them, each with its own
  Try this, Homework and solutions page. The URLs of the existing pages and the
  paths of the exercise files are unchanged.
  - 21a Errors and input
  - 29a Errors as interfaces
  - 31a Paths and folders
  - 33a Error types and exit codes
  - 34a Testing errors and files
  - 35a Waiting, measuring and testing the clock
  - 39a Stopping work with context
  - 45a The items API, 45b Testing handlers
  - 46a Many requests and a tested client
  - 47a A server that stops cleanly, 47b Shipping a program
  - 48a Interfaces and a thin main
- Retitled chapters:
  - Chapter 21: Functions
  - Chapter 39: select and timeouts
  - Chapter 45: JSON in and out
  - Chapter 47: Logging and settings
- References across the book point to the page that now teaches each topic.
- Header comments of the examples and homework that moved name their new page and
  problem number.

### Added

- New homework, so that each page has at least two problems:
  - 21a: yes or no, PIN check
  - 29a: age error, not enough gold
  - 31a: full paths in a folder
  - 35a: typing timer
  - 39: work until the bell
  - 45: recipes in JSON, a strict order reader
  - 45b: test a greeting API
  - 46a: a quotes client type
  - 47a: closed for maintenance
  - 47b: embed the rules, ask go vet
  - 48a: a clock you can set
- Chapter 29a: a worked type switch example (`exercises/29/08-type-switch.go`).

## [1.1.7] - 2026-12-21

### Changed

- Homework that only repeated a chapter example now asks for a new step:
  - Chapter 14: Censor (stars in place of a banned word).
  - Chapter 15: sum and average of two numbers.
  - Chapter 18: the times table of any number.
  - Chapter 19: half a times table, and a right-aligned triangle.
  - Chapter 20: the first big cube, and the largest even number.
- Chapter 26 homework uses value receivers that read or return a new value:
  rectangle, dog, price tag, room. The stack moved to Chapter 27 as a
  pointer-receiver problem.
- Chapter 27 homework: walking a point to a target with a loop on a method
  call, an `attack` function that changes another character through a pointer,
  and the stack.
- Chapter 28 homework: a numbered roll call that grows with `append`, party HP
  as a percentage, and a `takeDamage` pointer method called through `party[i]`.
- Chapter 29 homework: a promoted pointer method (`drive`), predicting which
  `describe` an inherited-looking call runs, building on a promoted `String`
  method, and a Challenge that uses an interface over two kinds of creature.
- Renamed homework files redirect to their new paths:
  - `exercises/18/homework/02-mult-table-7.go` to `02-mult-table.go`;
  - `exercises/26/homework/04-stack.go` to `exercises/27/homework/03-stack.go`;
  - `exercises/27/homework/03-rectangle.go` to
    `exercises/26/homework/01-rectangle.go`.

### Removed

- The Chapter 26 counter and calculator homework. Their URLs return `410 Gone`.

## [1.1.6] - 2026-12-21

### Added

- Chapter 22: length and capacity, why `append` must be assigned back to the same
  variable, and a diagram of two slices sharing their items
  (`exercises/22/06-capacity.go`).
- Chapter 26: a note that a struct copy shares the items of its slice fields.
- Chapter 27: a diagram of a pointer and the variable it points to.
- Chapter 29: the nil error trap, where a nil pointer returned as an `error` is not
  `nil` (`exercises/29/07-nil-error-trap.go`).
- Chapter 31: a section on functions without a name, before walking a folder tree
  (`exercises/31/11-function-literal.go`).
- Chapter 41: a short introduction to HTML: tags, attributes, a page skeleton and
  tables.
- Chapter 42: a table of the form elements the book uses.
- Chapter 43: template variables, `{{range $i, $task := .}}`
  (`exercises/43/07-range-variables.go`).
- Chapter 47: wrapping a handler (middleware), `http.Handler`,
  `http.HandlerFunc` and recording the status code
  (`exercises/47/09-wrap-handler.go`).
- Expense Tracker hints: `strings.Cut`, `strconv.ParseInt` and
  `slices.IndexFunc`, with one example each.

### Changed

- Chapter 16 teaches `if` and `switch`. Combining conditions with `&&`, `||` and
  `!` moved to Chapter 17 (`exercises/17/05-and-or-not.go`), with a short preview
  before the Chapter 16 homework. Block scope has its own heading.
- Chapter 17 shows the default value pattern directly, without the `||` mistake.
- Chapter 36: the older `Add`/`Done` form is a short note at the end.
- Chapter 42: the long-message command builds its 101 characters in the shell, so
  it can be copied and run.

### Removed

- `exercises/16/05-and-or-not.go`, replaced by `exercises/17/05-and-or-not.go`.
  Its URL returns `410 Gone`.

## [1.1.5] - 2026-12-21

### Changed

- The book is for Windows 11 and Ubuntu. Commands that differ between the two
  systems are shown as a pair, under "Windows:" and "Ubuntu:". Output that
  differs is shown for each system.
- The working folder is `C:\Workspace\Go` on Windows and `~/Workspace/Go` on
  Ubuntu, in place of `go-work`.
- Chapter 6 (Setup) is rewritten:
  - installing Go with `winget` or `apt`, with `snap` as the fallback on older
    Ubuntu releases, and Go 1.25 named as the minimum;
  - VS Code and the Go extension, with the tools fallback;
  - creating and opening the working folder, and the folder trust prompt;
  - the closing brackets VS Code adds as you type;
  - unpacking the exercise zip from the Downloads folder.
- End of input is Ctrl + Z then Enter on Windows, and Ctrl + D on Ubuntu.
- `-race` needs a C compiler. On Ubuntu that is `sudo apt install gcc`.
- Chapter 47 builds a program for the other system, from Windows or from Ubuntu.

### Added

- Quoting notes for PowerShell and bash (`$` in double quotes, single quotes).
- Notes on how Windows PowerShell 5.1 handles pipes and `>` redirection.
- A `cmd /c` form for redirecting log output on Windows.
- `-coverprofile` and `go tool cover -html` in Chapter 34.

## [1.1.4] - 2026-12-21

### Changed

- Commands are in `bash` blocks across the whole book. Their output is in a
  separate block after "Output:", and lines typed into a running program are
  in a block after "Input:". Version 1.1.3 had done this only in Chapter 30
  and the Text Adventure project.
- Compiler and `go vet` messages match Go 1.26.
- Random numbers use `math/rand/v2` and `rand.IntN`.
- Every `go.mod` uses `go 1.25`.
- Chapter numbers in the text are written without a leading zero.
- Chapter 43 examples are numbered in reading order: `05-text-template-danger.go`,
  then `06-template-file/`.
- Exit codes in the Chapter 35 homework follow the Chapter 32 rule: 2 for wrong
  usage.
- Indonesian: code blocks keep the English comments of the `.go` files. Terms are
  made consistent: argumen, output-nya, error-nya, men-test, memberi tahu.

### Fixed

- Wrong statements, cross-references, starter hints and solution details found in
  a review of the whole book, including:
  - the `Homework 31` to `35` headers of the Chapter 40 to 44 starters;
  - the order in which VS Code adds and removes imports on save;
  - the stop-the-server steps for the Chapter 46 homework;
  - the ports, error texts and paths shown for Windows.
- Three paragraphs that rendered as broken lists because a wrapped line started
  with a number or `+`.

## [1.1.3] - 2026-12-21

### Changed

- Sessions with a running program show the typed lines in their own
  block under "Input:", without the `> ` prompt, and the screen under
  "Output:".

## [1.1.2] - 2026-12-07

### Added
- Sitemap page (`/sitemap.html`) listing every book, language and page, linked
  from the landing page.
- XML sitemap per book at `/<book>/sitemap.xml`. `/sitemap.xml` is now a sitemap
  index.

### Changed
- Source files are sent with `X-Robots-Tag: noindex, follow`, keeping them out of
  search results.
- The formerly published PDFs return `410 Gone`.
- Removed exercise file `exercises/21/homework/04-swap.go` and its solution
  return `410 Gone`.

## [1.1.1] - 2026-11-26

### Fixed
- Links to the old web chapter numbers (31 to 35) and the old guestbook project
  (`project-06-guestbook`, `projects/06-guestbook/`) now redirect to their new
  places (chapters 40 to 44, `project-08-guestbook`).

## [1.1.0] - 2026-11-26

### Added
- Part 7, Command-line tools: files and `defer`, command-line arguments and
  flags, errors in depth, testing with `go test`, time and dates, and the To-do
  Tool mini-project.
- Part 8, Doing things at the same time: goroutines, channels, sharing data
  safely, `select`, timeouts and `context`, and the Duplicate Finder
  mini-project.
- Part 10, Real apps: building and calling JSON APIs, logging, configuration
  and shipping, structuring a larger program, and the Expense Tracker final
  project.

### Changed
- The web part is now Part 9, with chapters renumbered from 31–35 to 40–44 and
  the Guestbook project renumbered to 08. It uses the new chapters on errors,
  testing and concurrency.
- Book description and keywords reflect the new goal: writing small, useful
  apps.
- Indonesian pages keep common technical terms in English (client, test, loop,
  method, module, library, key, route, form, timeout, output and others)
  instead of translating them.

## [1.0.2] - 2026-11-05

### Added
- "All books" link to the landing page on chapter pages, the language picker and
  file listings.
- Inline paths to exercises and projects link to the file and open in a new tab.
- Search and sharing metadata on each page.

### Changed
- Source files are served as UTF-8 plain text, so they display in the browser.
- Links in `print.html` point to the live site.

### Removed
- PDFs are no longer published on the website.

### Fixed
- Sidebar: long headings and chapter links wrap, the language switcher stays on
  one line, and the mobile menu button no longer covers scrolled links.

## [1.0.1] - 2026-11-05

### Added
- `go-101-files.zip` with all exercises and projects, linked from the book's
  root page.

### Fixed
- Errors from a full review of the book: stated output and error messages, the
  number-guessing flowchart layout, and wording. Indonesian code comments are
  now translated.

## [1.0.0] - 2026-11-05

### Added

- Chapters 01 to 35, homework solutions and ten mini-projects, in English and
  Indonesian.
- Exercises and project code in Go, using the standard library only.
