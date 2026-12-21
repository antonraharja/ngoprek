# 11a. A plan, line by line

The plan in [Chapter 11](11-plan-mode-and-specs.html) had six steps and
one surprise. Plans for real features are longer, and the mistakes in
them are small: a default nobody chose, a format that does not match the
one already in the database, a line near the end that adds a feature you
did not ask for. Each one is cheap to change in the plan and expensive to
find in the code.

This page takes one realistic plan for Snipbox v2 and reads it line by
line, then edits it, decides when a plan should be rejected instead, and
splits the result into commits. The plan and the edited plan are in
`exercises/11/practice/`.

## The request

Snippets should expire. The prompt, in plan mode:

```text
/plan Snippets can expire. The author chooses when creating a snippet.
Expired snippets are not shown anywhere: not in the list, not on the
snippet page, not in the raw view. Work on the current code (v2, with
accounts).
```

The prompt says what should happen and leaves the rest open on purpose,
to see what the plan fills in.

## The plan

Claude reads `store.go`, `handlers.go`, the templates and the tests, and
answers with a plan. A shortened example:

```text
Plan: snippet expiry

Context: snippets are stored in store.go; created is stored as
"2006-01-02 15:04:05" in UTC.

1. Schema: add `expires TEXT` to the CREATE TABLE snippets statement.
2. Snippet struct: add Expires *time.Time.
3. CreateSnippet: store expires as
   time.Now().Add(d).Format(time.RFC3339), NULL for "never".
4. new.html: a select "Expires" with 1 hour, 1 day, 1 week and never;
   1 week selected by default.
5. createSnippet: parse the option; unknown values fall back to 1 week.
6. ListSnippets and Snippet: add
   AND (expires IS NULL OR expires > datetime('now')).
7. main.go: start a goroutine that deletes expired snippets every minute.
8. view.html: show "expires in 3 days" using github.com/dustin/go-humanize.
9. While here: add an edit page so owners can change the expiry later.
10. Update the tests that break.
11. Run go test ./...
```

It looks complete. Eleven steps, every layer covered, a test run at the
end. Read it again with one question per line: what does this line
assume, and is that assumption true?

## Line 1: the schema that does not change

Snipbox applies its schema with `CREATE TABLE IF NOT EXISTS` every time
it starts. On a new database, the new column is there. On the database
that already holds your snippets, the table exists, so the statement
does nothing. You can see it with `sqlite3`:

```bash
sqlite3 old.db "CREATE TABLE IF NOT EXISTS snippets (id INTEGER PRIMARY KEY, title TEXT NOT NULL);"
sqlite3 old.db "CREATE TABLE IF NOT EXISTS snippets (id INTEGER PRIMARY KEY, title TEXT NOT NULL, expires TEXT);" ; echo "exit $?"
```

Output:

```text
exit 0
```

```bash
sqlite3 old.db "SELECT id FROM snippets WHERE expires IS NULL OR expires > datetime('now');"
```

Output:

```text
Error: in prepare, no such column: expires
  SELECT id FROM snippets WHERE expires IS NULL OR expires > datetime('now');
                  error here ---^
```

The second statement succeeds and adds nothing. Every test passes,
because tests use a fresh `:memory:` database. The first start on the
real server fails on the first page view.

The plan needs a migration: check whether the column exists, and if
not, `ALTER TABLE snippets ADD COLUMN expires TEXT`. And a test that
starts from a database created by the old schema.

## Lines 3 and 6: two time formats

Line 3 writes `2026-12-16T10:00:00+07:00`. Line 6 compares it with
`datetime('now')`, which SQLite writes as `2026-12-16 05:50:57`. SQLite
compares these as text:

```bash
sqlite3 old.db "SELECT datetime('now');"
```

Output:

```text
2026-12-16 05:50:57
```

```bash
sqlite3 old.db "SELECT '2026-12-16T10:00:00+07:00' > '2026-12-16 09:00:00';"
```

Output:

```text
1
```

10:00 at +07:00 is 03:00 UTC, which is *before* 09:00 UTC, but the text
comparison says it is later, because `T` sorts after a space. A snippet
would stay visible for up to a day after it expired, depending on the
time zone of the server. The context line at the top of the plan even
names the format already in use; step 3 does not follow it.

Fix: store `expires` in the same format and zone as `created` (the
`timeFormat` constant, UTC), and compare with a value in that format.

## Lines 4 and 5: values nobody chose

"1 week selected by default" and "unknown values fall back to 1 week"
are two decisions the prompt did not make. The first is a product
decision: should a snippet expire unless the author says otherwise?
For a snippet app, "never" is at least as likely. The second hides
errors: a form that sends `expires=2w` because of a typo in a template
silently gets a week. Snipbox answers bad input with 422 everywhere
else.

In the edited plan: no default, the author must choose (or "never" is
the default because *you* decided it), and an unknown value gives 422.

## Line 6: which queries

The prompt said "not shown anywhere". Line 6 changes `ListSnippets` and
`Snippet`. `Snippet` is used by the snippet page and the raw view, so
both are covered. But `DeleteSnippet` deletes by id and owner without
looking at expiry. Should an owner be able to delete an expired snippet?
Probably yes, but it is a question, and it should be in the plan, not
discovered in review.

## Line 7: a goroutine nobody stops

A loop in `main` that deletes rows every minute adds three things the
prompt did not ask for: permanent deletion of data, a background
process with no way to stop it cleanly, and an error that has nowhere
to go. Snipbox v2 has no graceful shutdown; a delete running when the
process is killed is cut off mid-statement.

The prompt asked for expired snippets not to be *shown*. Line 6 already
does that. Deleting them is a separate decision with its own risk (data
loss) and belongs in *Later* until someone asks for it.

## Line 8: a new dependency

Snipbox's spec allows `modernc.org/sqlite` and `golang.org/x/crypto`,
and no other modules. Line 8 adds one to format "in 3 days". Formatting
a duration in days is a few lines of standard library code. If the
dependency is worth it, that is your call, not a step in a plan.

## Line 9: scope creep

"While here" in a plan is a feature request you did not make. An edit
page needs a form, a handler, an ownership check, a test for the
ownership check, and a decision on whether the body can be edited too.
It goes in *Later*.

## Lines 10 and 11: the tests

"Update the tests that break" gives permission to change tests until
they pass. The plan should instead list the new tests:

- an expired snippet is absent from the list, gives 404 on its page and
  on its raw view;
- a snippet with "never" stays visible;
- an unknown expiry value gives 422;
- the migration adds the column to a database made by the old schema,
  and existing snippets stay visible.

And existing tests should pass *unchanged*. If one breaks, that is news
to discuss, not a step. Step 11 should also run `go vet ./...`.

## The edited plan

Answer the plan by keeping planning ([Chapter 11](11-plan-mode-and-specs.html)
explains the options), and say what to change. Or press Ctrl+G and edit
the text yourself. The result, also in
`exercises/11/practice/11a-edited-plan.txt`:

```text
Plan: snippet expiry (edited)

1. Migration in OpenStore: if snippets has no expires column, run
   ALTER TABLE snippets ADD COLUMN expires TEXT. Test: open a database
   created with the v2 schema, check the column exists and old snippets
   are still listed.
2. Snippet.Expires *time.Time. Store expires with timeFormat in UTC,
   NULL for never.
3. new.html: select "Expires": 1 hour, 1 day, 1 week, never. No option
   preselected; the field is required.
4. createSnippet: unknown or missing value -> 422 with the form again.
5. ListSnippets and Snippet: AND (expires IS NULL OR expires > ?) with
   now in timeFormat UTC as the parameter.
6. view.html: show the expiry time in UTC with the same date format as
   created. No new dependency.
7. Tests: expired snippet absent from list, 404 on page and raw; never
   stays; unknown value 422; migration test. Existing tests unchanged.
8. Run go vet ./... and go test ./...

Later: deleting expired rows; editing a snippet's expiry.
Question: may an owner delete an expired snippet? (Answer: yes; no
change needed, DeleteSnippet does not check expiry.)
```

Eight steps instead of eleven, and every value in it was decided by
you.

## Edit or reject

This plan was worth editing: its structure was right (schema, store,
handler, template, tests) and the problems were in details. Reject a plan
and start again when:

- **It rests on a wrong assumption.** If the plan had put expiry in a
  new table because it misread how snippets are stored, every step after
  that would be built on it.
- **More than about a third of it needs changing.** Editing that much
  produces a plan nobody wrote as a whole.
- **It answers a different question.** A plan for deleting expired
  snippets, when you asked for hiding them.

To reject, keep planning and say plainly that the approach is wrong and
why, or leave plan mode with Esc and write a better prompt. The second
is often faster: the problem was usually in the prompt. Here, the
prompt could have said "Do not add dependencies; ask before any default
value; existing tests must pass unchanged", and lines 4, 5, 8 and 10
would not have been written.

::: try-this
Take the original eleven-line plan and write the one or two sentences
you would add to the *prompt* so that the next plan avoids each problem.
Compare with the constraints in Snipbox's `CLAUDE.md`
(`projects/04-snipbox-v2/finished/CLAUDE.md`): which of them would
already have applied if that file had been loaded?
:::

## From plan to commits

An approved plan is not one commit. Each commit should leave the app
working and its tests passing, so that any commit can be reverted alone
([Chapter 19](19-small-steps.html)):

1. **Migration**, with the migration test. The app runs as before; the
   column exists and is empty.
2. **Store**: write and filter `expires`, with store tests. Nothing in
   the interface uses it yet; every snippet has NULL, so nothing changes
   for users.
3. **Form and handler**: the select, the 422, the handler tests.
4. **Display** on the snippet page.

Give Claude one step per prompt, with the step from the plan pasted or
referenced, and review and commit between them. The plan lives in the
session; if the work spans sessions, save the edited plan to a file
first and start each session from it.

## Homework

::: homework
### Problem 1 — Read a plan

`exercises/11/homework/11a-01-plan.txt` is a plan for adding tags to
snippets. Find at least five problems, with the line number of each and
what you would write instead.

### Problem 2 — Commits

Split your corrected tags plan from Problem 1 into commits. For each,
say what is tested and why the app still works after it alone.

### Problem 3 — The prompt behind the plan

Write the plan-mode prompt for tags that would have avoided the
problems you found in Problem 1.

### Challenge — Edit or reject

`exercises/11/homework/11a-04-plan.txt` is another plan for expiry.
Decide whether to edit it or reject it, and write the message you would
send.
:::

Stuck or finished? Open the
[homework solutions page](11a-a-plan-line-by-line-solutions.html).
