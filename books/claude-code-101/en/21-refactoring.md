# 21. Refactoring

Refactoring changes the structure of code without changing what it does.
It is one of the jobs agents do well: the changes are mechanical, spread
over many lines, and tedious by hand. It is also where an agent can do
damage quietly. A behavior change hidden in a 200-line refactor is hard
to see, and an agent that cannot make the tests pass may change the
tests.

This chapter sets up the rules that make a refactor with Claude safe:
tests first, one change per prompt, test files untouched, a commit after
each step. The examples use `exercises/21/before/`, a version of Snipbox
v1 with duplicated code. Refactored step by step, it becomes the v1 you
built in Part 4.

## The safety net comes first

A refactor is only as safe as the tests around it. Before asking for
one, check what the tests cover:

```bash
cd exercises/21/before
go test -cover ./...
```

Output:

    ok  	example.com/snipbox	0.026s	coverage: 67.3% of statements

Two thirds of the statements run during the tests. Which ones do not?

```bash
go test -coverprofile=cover.out ./...
go tool cover -func=cover.out
```

Output (the lines for `handlers.go` and `store.go`):

    example.com/snipbox/handlers.go:18:	home		66.7%
    example.com/snipbox/handlers.go:31:	healthz		0.0%
    example.com/snipbox/handlers.go:40:	newSnippetForm	0.0%
    example.com/snipbox/handlers.go:44:	createSnippet	77.8%
    example.com/snipbox/handlers.go:74:	viewSnippet	83.3%
    example.com/snipbox/handlers.go:92:	rawSnippet	69.2%
    example.com/snipbox/store.go:41:	OpenStore	66.7%
    example.com/snipbox/store.go:58:	Close		100.0%
    example.com/snipbox/store.go:61:	Ping		0.0%
    example.com/snipbox/store.go:64:	CreateSnippet	75.0%
    example.com/snipbox/store.go:74:	Snippet		83.3%
    example.com/snipbox/store.go:95:	ListSnippets	87.5%
    example.com/snipbox/store.go:129:	escapeLike	100.0%

A refactor of `viewSnippet` and `rawSnippet` is reasonably covered. A
refactor of `healthz` is not covered at all: if it broke, no test would
say so. The missing lines in the covered functions are mostly error
branches (a database that fails), which is normal.

Coverage is a hint, not a proof. A line can run during a test without
any assertion checking its result. Read the tests for the code you are
about to change, not only the percentage.

When the net has holes, fill them before the refactor, in a separate
step:

```text
Add tests for the current behavior of healthz and newSnippetForm.
Do not change any non-test file. If a test shows behavior that looks
wrong, keep the test matching the current behavior and tell me.
```

The last sentence matters. Tests written before a refactor describe what
the code does now. If Claude finds a bug while writing them, you want to
hear about it, not have it fixed in the same commit.

## One refactor per prompt

`exercises/21/before/store.go` has the same scanning code twice: once in
`Snippet`, once in the loop of `ListSnippets`. `handlers.go` has the same
twelve lines that parse the `{id}` and load the snippet in both
`viewSnippet` and `rawSnippet`. Those are two refactors. Ask for one:

```text
Refactor store.go: Snippet and ListSnippets both scan a row into a
Snippet and parse the created time. Move that into one function
scanSnippet that takes something with a Scan method, so it works for
both *sql.Row and *sql.Rows.

Behavior must not change. Do not edit any *_test.go file.
Run go vet ./... and go test ./..., then show git diff --stat.
```

The prompt names the duplication, the shape of the result, and three
rules: no behavior change, no test edits, and a check at the end. A
vague "clean up store.go" invites Claude to rename things, reorder
functions and improve comments in the same diff.

Claude's answer ends with the checks. Run them yourself as well; the
diff is what you commit, not the summary:

```bash
git diff --stat
```

Output:

     store.go | 42 +++++++++++++++++++++---------------------
     1 file changed, 21 insertions(+), 21 deletions(-)

One file, as asked. Then the test files:

```bash
git diff --stat -- '*_test.go'
```

This prints nothing: no test file changed. Then the tests:

```bash
go test -count=1 ./...
```

Output:

    ok  	example.com/snipbox	0.008s

`-count=1` stops Go from reusing a cached result, so the tests really
run against the new code. Commit, then ask for the second refactor in a
new prompt:

```bash
git commit -am "Extract scanSnippet from Snippet and ListSnippets"
```

The result of the first refactor is the `scanSnippet` function and the
`scanner` interface of Snipbox v1:

```go
type scanner interface{ Scan(dest ...any) error }

func scanSnippet(sc scanner) (Snippet, error) {
	var sn Snippet
	var created string
	if err := sc.Scan(&sn.ID, &sn.Title, &sn.Body, &created); err != nil {
		return Snippet{}, err
	}
	// ... parse created ...
}
```

Both `*sql.Row` and `*sql.Rows` have a `Scan(dest ...any) error` method,
so both satisfy the interface without any change to them.

## Why one at a time

Two refactors in one diff cost more than two diffs:

- When a test fails, you cannot tell which change caused it.
- The review is harder: lines of both changes mix in the same hunks.
- A bad second step forces you to throw away a good first step, unless
  you split the diff by hand.

With a commit after each step, a failed step costs one `git restore`.
[Chapter 19](19-small-steps.html) made the same point for features; it
holds even more for refactors, because a refactor is supposed to change
nothing visible.

::: try-this
In `exercises/21/before/`, make a Git repository and commit. Then ask
for the second refactor (`snippetFromURL`) with a prompt in the same
shape as the first. Check the three things: the file list, the test
files, the test run.
:::

## Tests that changed

Sometimes a refactor does need test changes. Renaming an exported
function or changing a signature breaks the test code that calls it. The
rule is not "never touch tests", but "test changes are visible and
mechanical". Two ways to keep them so:

- Say it in the prompt: "Test files may change only where they call
  `CreateSnippet`; no assertion may change."
- Split it: first the refactor with the old function kept as a thin
  wrapper, then a second commit that updates the callers and removes the
  wrapper.

When a test file changes, read the hunk with the same care as in
[Chapter 20](20-reviewing-code.html). An assertion whose expected value
changed means the behavior changed, whatever the commit message says.

## Behavior outside the tests

Tests check what someone thought to check. For a web app there is a
cheap extra check: save the output of a fixed list of pages from the old
build, then from the new build, and compare. `exercises/21/snapshot-pages.sh`
does this with `curl`:

```bash
./snapshot-pages.sh http://localhost:4000 out-before
# stop the old build, start the new one on the same database file
./snapshot-pages.sh http://localhost:4000 out-after
diff -r out-before out-after && echo "no differences"
```

Output, comparing `exercises/21/before/` with Snipbox v1 on a database
with one snippet:

    saved 7 pages in out-before
    saved 7 pages in out-after
    no differences

Each saved file holds the page body and its status code, so a page that
went from 404 to 500 shows up as well. Pages that contain the current
time cannot be compared this way; Snipbox shows only stored times.

## /simplify

Claude Code includes a `/simplify` command. It runs several review
agents in parallel on the changed code, each looking for one kind of
improvement: code that could reuse something that exists, code that
could be simpler, inefficient code, and code at the wrong level of
abstraction. Then it applies the fixes. It does not look for bugs; that
is `/code-review` ([Chapter 20](20-reviewing-code.html)). A target can
follow the command, for example a file or directory.

Use it like any other refactor:

- Start from a commit, so its changes form one diff.
- Run the tests and compare pages afterwards.
- Review the diff. Accept what makes the code clearer, and drop what
  only moves it around. `git restore` on a single file drops its
  changes.
- If it changes many files, commit the parts separately with
  `git add -p`.

A simplification proposal is a claim like a review finding. "This
function is unused" can be wrong when something calls it through an
interface, a template or reflection.

## How big should the structure be?

Snipbox is a single `package main` of about a thousand lines in v2.
Claude, asked to "improve the structure", will often suggest splitting
it into `internal/store`, `internal/web` and `cmd/snipbox`. That is a
reasonable layout for a larger app, and it moves almost every line,
which makes every later diff in this book harder to compare. For a
question like this, ask for options before any code:

```text
Do not change any files. Snipbox is one package main with about 1000
lines. Give me two or three options for its package layout, with what
each would cost now (files moved, tests changed) and what it would make
easier later. Recommend one, and say what would make you change the
recommendation.
```

This book keeps one package. The decision goes into `CLAUDE.md`, so a
later session does not reopen it.

## Homework

Files for the homework are in `exercises/21/`.

::: homework
### Problem 1 — Fill the net

Using the coverage output in this chapter, list the functions in
`exercises/21/before/` that no test runs. For each, write one test you
would ask for before refactoring it, as a sentence ("GET /healthz returns
200 and the body ok"). Then write the prompt for those tests.

### Problem 2 — Two refactors, two commits

Do both refactors on `exercises/21/before/` with Claude, one prompt and
one commit each. After each step, check the file list, the test files
and the test run. At the end, compare your result with
`projects/03-snipbox-v1/finished/` using `diff -r`. Explain every
difference you find.

### Problem 3 — Extract the validation

`createSnippet` in Snipbox v1 checks the title and the body inline.
Write the prompt that moves this check into a function
`validateSnippet(title, body string) []string`, with a new unit test file
for it. Which test file may change, and which may not?

### Challenge — A refactor that is not one

Someone simplifies `render` in `app.go` so it executes the template
straight into the `http.ResponseWriter` instead of into a buffer first.
The tests still pass. What behavior changed? Describe a template error
and what the browser receives before and after.
:::

Stuck or finished? Open the
[homework solutions page](21-refactoring-solutions.html).
