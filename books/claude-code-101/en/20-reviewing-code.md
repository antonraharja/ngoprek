# 20. Reviewing Claude's code

At the end of Part 4, Snipbox v1 works, its tests pass, and every step
is a commit. Part 5 changes the app a lot: refactoring, user accounts, a
better interface, faster queries. Each of those changes is a diff that
Claude writes and you accept. This chapter covers how to read such a
diff before accepting it.

The rule from the introduction applies here: you are responsible for
every line. A passing test run tells you that the tests you have still
pass, nothing more. It does not tell you that a test was deleted, that a
new error is ignored, or that the code does what its comment claims.

## Where the diff comes from

Review needs a clean starting point. Before giving Claude a task, commit
or stash what you have ([Chapter 05](05-why-version-control.html)). Then
everything Claude changes shows up in Git:

```bash
git diff --stat           # which files changed, and how much
git diff                  # every changed line
git diff -- '*_test.go'   # only the test files
git status                # new files, which git diff does not show
```

Inside a session, `/diff` shows the working-tree changes, including the
edits Claude has just made. It is useful while Claude is still working.
For the review itself, a terminal or an editor diff view next to the
session is easier to read, and it is the same view you use for changes
written by people.

New files are not part of `git diff` until they are staged. Run
`git status` and read every new file in full.

## A reading order

Read a diff in this order. Each step is cheap and finds a different kind
of problem.

1. **The file list.** `git diff --stat` first. Compare it with the task.
   A task about the snippet form that changes `style.css` and `main.go`
   has grown. Ask why before reading further.
2. **The tests.** `git diff --stat -- '*_test.go'`. A test file that
   changed needs a reason. A deleted test case, a loosened assertion or a
   new `t.Skip` is a red flag: it is the easiest way to make a failing
   run pass.
3. **Each hunk, against its claim.** Read the comment or the commit
   message, then the code, and check that the code does what the text
   says. Agents write confident comments.
4. **The edges.** For each new input: what happens when it is empty,
   negative, huge, or not a number? For each new error: is it returned,
   logged or dropped?
5. **Old data.** A change to the schema or to a stored format meets
   rows that already exist. What happens to them?
6. **Run it.** Build, test, then use the feature by hand once, including
   one wrong input.

## What goes wrong in agent diffs

The problems below are not specific to Claude: people write them too.
They show up more often in agent diffs because the agent works fast,
wants the task to be finished, and fills gaps instead of asking.

| Problem | What it looks like |
|---|---|
| Scope creep | Renamed variables, reformatted files, a changed color, "while I was here" fixes. Each may be fine; together they hide the change you asked for |
| Invented APIs or behavior | A call to a function that does not exist (the compiler catches this one), or a comment that claims a library does something it does not (nothing catches this one) |
| Silently changed tests | A test case removed, an expected value updated to match the new output, a test skipped |
| Swallowed errors | `_ = f()`, `x, _ := strconv.Atoi(s)`, a `db.Exec` whose result is ignored |
| Made-up defaults | An empty input becomes 7, 30, `:8080` or `localhost` without anybody deciding so |
| Dead code | A helper that nothing calls, often left from an earlier attempt in the same session |
| Missing validation | A new form field passed straight to the database or to arithmetic |
| Data compatibility | A new column that is `NULL` for every existing row, and a query that drops those rows |

Made-up defaults deserve a note. When a prompt does not say what should
happen for an empty value, a model picks something reasonable. The
result looks like a decision, but nobody made it. The Snipbox
`CLAUDE.md` from [Chapter 12](12-claude-md-and-memory.html) forbids
this, and a review checks it anyway: `CLAUDE.md` is context, not
enforcement.

## A diff to review

`exercises/20/expiry.patch.txt` is a change to Snipbox v1 of the kind an
agent produces from a short prompt:

```text
Add expiry to snippets: the new-snippet form gets a number of days,
and expired snippets are not shown.
```

Apply it on a branch of v1 and look at the file list:

```bash
cp -r projects/03-snipbox-v1/finished snipbox-review
cd snipbox-review
git init -q && git add -A && git commit -qm "Snipbox v1"
git switch -c expiry
git apply ../exercises/20/expiry.patch.txt
git diff --stat
```

Output:

     handlers.go        | 14 +++++++++-----
     handlers_test.go   |  1 -
     static/style.css   |  4 ++--
     store.go           | 24 +++++++++++++++++-------
     store_test.go      | 12 ++++++------
     templates/new.html |  2 ++
     6 files changed, 36 insertions(+), 21 deletions(-)

(Paths in the commands depend on where you unpacked the book's files.)

The build and the tests are fine:

```bash
go vet ./... && go test ./...
```

Output:

    ok  	example.com/snipbox	0.009s

Now the reading order. Step 1: `static/style.css` changed, and the task
says nothing about styling. The hunk changes the link color and the page
width. That is scope creep: not wrong, but not asked for, and it makes
the real change harder to see. It goes into its own commit or is
dropped.

Step 2, the tests:

```bash
git diff -- handlers_test.go
```

Output:

```diff
@@ -89,7 +89,6 @@ func TestCreateValidation(t *testing.T) {
 	}{
 		{"empty title", "", "body"},
 		{"empty body", "title", "   "},
-		{"long title", strings.Repeat("a", maxTitle+1), "body"},
 	}
```

The title limit did not change, so there is no reason to remove this
case. The changes in `store_test.go` are different: they add the new
`days` argument to existing calls, which the new signature requires.
Mechanical changes like these are fine; check that they are only
mechanical.

Step 3, a comment against its code. In `store.go`:

```go
	// Add the expires column. SQLite removes rows automatically once
	// their expires time has passed.
	db.Exec(`ALTER TABLE snippets ADD COLUMN expires TEXT`)
```

SQLite has no such feature. A column named `expires` is a column like
any other. The comment is an invented behavior, and the line under it
drops an error. Run the statement a second time, as every restart of
the app does:

```bash
sqlite3 snipbox.db "ALTER TABLE snippets ADD COLUMN expires TEXT"
```

Output:

    Error: in prepare, duplicate column name: expires

The patch ignores that error on purpose, because it happens on every
start. It also ignores every other error the statement could return, so
a migration that fails for a real reason goes unnoticed.

That is three findings from three steps, without running the feature.
The patch has more: the homework asks for them, with a way to prove
each one.

::: try-this
Apply the patch and run `git diff -- handlers.go`. Read only the four
lines that read the `expires` field. Write down every input for which
they do something you would not expect. Then read
[the next section](#review-with-claude) and compare your list with what
a review command finds.
:::

## Review with Claude

Claude Code has review built in. In the version used for this book
(2.1.348):

- `/code-review` reviews the current diff for correctness bugs. It does
  not look at style. `/review` is the same command.
- An effort level can come first: `low`, `medium`, `high`, `xhigh` or
  `max`. Higher levels look harder and report more, including less
  certain findings, and cost more. `ultra` runs a deep review in the
  cloud. With no level, the command reuses the level you gave last.
- A target can follow: a pull request number, a branch or a path.
- `--fix` applies the findings to the working tree after the review.
  `--comment` posts them as comments on a pull request.

```text
/code-review high
```

On Claude Opus 5.5 and later models, at every level except `max`,
nitpicks and bugs that existed before the change are left out unless you
ask for them with `--include-nits` or `--include-pre-existing`. Run `/help` to see the options of your
version.

A review command reads the diff without the conversation that produced
it. That is its strength: it is not anchored on the reasons the author
had. It is also its limit: it does not know what you asked for, so it
cannot see that a requirement was missed or that `style.css` was not
part of the task. Scope is your part of the review.

Do not start with `--fix`. Read the findings first, decide which ones are
real, and only then let Claude fix those. A finding is a claim, and
claims can be wrong.

## A review in a fresh session

The session that wrote the code is the worst reviewer of it. It
remembers why every line is there and reads the diff in that light. For
a change that matters, review in a new session: `/clear`, or a second
terminal with a new `claude`. Give it the task, not the conversation:

```text
Review the uncommitted changes in this repository (git diff, and new
files from git status). The task was: "Add expiry to snippets: the
new-snippet form gets a number of days, and expired snippets are not
shown."

Report:
- anything in the diff that the task did not ask for
- changes to test files, and whether each is justified
- errors that are ignored
- inputs that are not validated, with an example value
- behavior that differs from what a comment or name claims
- what happens to snippets that existed before this change

Do not change any files. For each finding give file:line and a way to
reproduce it.
```

The last line matters. A review that edits files mixes finding and
fixing, and the next diff is harder to read than the first one.

## A second opinion from a subagent

Inside a running session you can ask for a review that does not share
the session's reasoning:

```text
Use a subagent to review the current diff for correctness problems.
Give it the task description and the diff, not my reasons for the
design. Report its findings without fixing anything.
```

A subagent starts with only what it is given, so it reads the diff more
like a stranger would. [Chapter 13](13-the-context-window.html) covers
subagents as a way to keep the main context small;
[Chapter 33](33-extending-claude-code.html) shows how to define a
reviewer subagent of your own.

## You decide

Reviews produce lists. Each item gets one of three answers:

- **Accept**: the finding is real. Fix it, preferably with a test that
  fails before the fix ([Chapter 18](18-tests.html)).
- **Reject**: the finding is wrong, or the behavior is intended. If it
  was a reasonable question, say so in a comment or in `CLAUDE.md`, so
  the next review does not raise it again.
- **Ask**: you cannot tell. Reproduce it before deciding.

When the diff as a whole is wrong (too large, wrong approach, mixed
tasks), do not fix it line by line. Throw it away and ask again with a
better prompt:

```bash
git restore .          # drop changes to tracked files
git clean -n           # list new untracked files that would be removed
```

Then remove the new files you do not want. A second attempt with what
you learned from the first is usually faster than repairing the first.

::: warn
`git restore .` cannot be undone. It deletes uncommitted changes in the
working tree, including your own. Run `git status` first.
:::

## Homework

Files for the homework are in `exercises/20/`.

::: homework
### Problem 1 — The rest of the expiry patch

Apply `exercises/20/expiry.patch.txt` to a copy of Snipbox v1 as shown in
this chapter. The chapter found three problems (scope creep in
`style.css`, a removed test case, an invented behavior with an ignored
error). Find at least five more. For each, write the file and line, the
category from the table in this chapter, and an input that shows it.

### Problem 2 — Prove it

For three of your findings, prove them with commands: run the app with
the patch, create snippets with `curl`, and show the output that is
wrong. One of them should involve a database created by v1 *before* the
patch was applied.

### Problem 3 — The review prompt

Write the prompt you would give a fresh session to review the expiry
patch, without looking at the one in this chapter. Then compare. What
did you leave out, and would it have mattered for this patch?

### Challenge — Accept, reject, ask

Take your list from Problem 1 and decide for each item: accept, reject or
ask. For two accepted items, write the test that fails before the fix.
:::

Stuck or finished? Open the
[homework solutions page](20-reviewing-code-solutions.html).
