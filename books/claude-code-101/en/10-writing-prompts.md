# 10. Writing prompts

A prompt is the only description of the task that Claude gets. It does
not see the ticket, the conversation you had with a colleague, or the
picture in your head of the finished feature. When the result is wrong,
the cause is often a prompt that left a decision open, and Claude made
it for you.

This chapter shows what a prompt for a coding task should contain, with
weak and strong versions of the same request, all for Snipbox, the app
you start building in Part 4.

## The five parts of a task prompt

A prompt for a change to code does five things. Not every prompt needs
all five spelled out, but each one you leave out is a decision that
Claude makes.

1. **Goal.** What should be different when the work is done, in terms of
   behaviour, not files. "Visitors can search snippets by title" is a
   goal. "Edit `handlers.go`" is not.
2. **Context.** What Claude cannot find by reading the repository: why
   the change is needed, who uses it, decisions already made, links to
   the files that matter.
3. **Constraints.** What must stay as it is, which libraries are allowed,
   which files not to touch, style rules.
4. **Definition of done.** The conditions under which you will accept the
   work. A list you could tick off.
5. **How to verify.** The command that proves it works: a test, a build,
   a `curl` call. Claude can run it and read the result before it tells
   you it has finished.

The last part matters most with an agent. A chat model can only say that
the code should work. Claude Code can run `go test ./...` and fix what
fails, but only if it knows which command counts as proof.

## Weak and strong

### A search box

Weak:

```text
add search
```

Claude has to guess where the box goes, what is searched (title, body,
both), whether the match is case-sensitive, what happens with an empty
query, and how to test it. It will guess something reasonable. It may
not be what you wanted.

Strong:

```text
Add search to the snippet list on the home page.

- A GET form on / with one field named q.
- Match q against title and body, case-insensitive, anywhere in the text.
- An empty q shows the normal list (newest 50).
- Characters % and _ in q must match themselves, not act as wildcards.
- Use a parameterised query; no string concatenation into SQL.

Done when: go test ./... passes and there is a store test for the
% and _ case. Do not change the snippet page or the database schema.
```

This prompt has a goal (the first line), constraints (parameterised
query, schema unchanged), a definition of done and a way to verify it.

### A bug

Weak:

```text
the snippet page is broken, fix it
```

Strong:

```text
GET /snippets/abc returns 500 and the log shows:

    strconv.ParseInt: parsing "abc": invalid syntax

A snippet id that is not a positive integer should give 404, the same
page as a missing snippet. Add a handler test for /snippets/abc and
/snippets/0, then fix it. Run go test ./... before you finish.
```

The strong version includes the observed behaviour, the error text
exactly as printed, the expected behaviour and the test that should
exist afterwards.

### A refactor

Weak:

```text
clean up the code
```

Strong:

```text
handlers.go is 400 lines. Split the snippet handlers and the account
handlers into snippets.go and accounts.go in the same package.
Move code only: no renames, no behaviour changes, no new
abstractions. go vet ./... and go test ./... must pass before and after.
```

"Clean up" gives Claude permission to change anything. Saying *move code
only* keeps the diff small enough to review, which is the subject of
[Chapter 20](20-reviewing-code.html).

::: try-this
Take a task from your own work this week and write it as a one-line
prompt. Then rewrite it with the five parts. Count the decisions the
first version left open.
:::

## Ask questions first

When you are not sure what you want, say so, and let Claude ask:

```text
I want to add an expiry date to snippets. Before you write any code,
ask me the questions you need answered: what happens to expired
snippets, who can set the date, what the default is if there is one.
Ask them one at a time.
```

A related form names the decisions you want to keep:

```text
Add pagination to the home page. Ask me before deciding the page size
and the URL parameter names.
```

Claude stops at those points and asks. Everything else it decides.

## One task per prompt

A prompt with three unrelated tasks gives you one large diff with three
changes mixed together. If one of them is wrong, you have to untangle it.

```text
Add search, fix the date format on the snippet page, and update
the README.
```

Send these as three prompts, and commit after each one
([Chapter 19](19-small-steps.html)). Small steps are easier to review,
easier to undo, and keep the context window smaller
([Chapter 13](13-the-context-window.html)).

The exception is a list of changes that are really one change, such as
"rename `Snippet.Text` to `Snippet.Body` everywhere".

## Pointing at files

Type `@` followed by a path to include a file in the prompt:

```text
@store.go @handlers.go
ListSnippets is called with a limit of 50 in one place and 20 in
another. Make both use one constant.
```

Claude can find files on its own by searching, but naming them saves
the search and removes the chance that it picks a file with a similar
name. `@` followed by a directory shows its listing. Very large files
are not included whole; for those, name the function or line range in
the text.

## Pasting errors whole

Paste the complete error output, not a summary of it. "The test fails"
tells Claude nothing. The output tells it the test name, the file and
line, what was expected and what came back. This one comes from a later
version of Snipbox, with accounts, after the escaping of `%` in search
was removed:

```text
go test ./... fails:

--- FAIL: TestListSnippetsSearchEscapesWildcards (0.00s)
    store_test.go:75: got [{ID:2 OwnerID:1 Owner:ana Title:1000 done Body:x Public:true Created:2026-12-16 04:55:43 +0000 UTC} {ID:1 OwnerID:1 Owner:ana Title:100% done Body:x Public:true Created:2026-12-16 04:55:43 +0000 UTC}], want only "100% done"
FAIL
FAIL	example.com/snipbox	0.527s
```

Better still, let Claude run the command itself:

```text
Run go test ./... and fix the failing test. Do not change the test.
```

The last sentence is a constraint worth writing often. Without it, the
shortest way to make a test pass is to change what it expects.

You can also run a command in your own session with `!` at the start of
the prompt. The command runs in your shell and its output is added to
the conversation, so Claude sees it in the next turn:

```text
! go test ./...
```

## Saying what not to touch

Claude tends to fix things it notices on the way. That is often useful
and sometimes not. If you want a focused change, say what is off limits:

- "Do not change the database schema."
- "Do not add dependencies."
- "Do not touch files outside `internal/store/`."
- "Do not reformat code you do not otherwise change."
- "If you find other problems, list them at the end; do not fix them."

The last one keeps the diff small without losing what Claude found.

## Asking for options

For a decision you have not made yet, ask for options before code:

```text
Snipbox needs sessions for logged-in users. Give me three ways to store
them (for example cookie-only, server-side in SQLite, a library), with
what each costs in code, in security and in operations. Do not write
code yet.
```

Then pick one and say which in the next prompt. The comparison stays in
the conversation, so Claude knows why you chose it.

## Prompts that invite made-up values

Some prompts make Claude fill gaps with plausible values. A port number,
a database path, a timeout, an admin email, a page size. Each guess
ends up in code as a default that nobody decided.

```text
Make the server configurable.
```

Claude will probably add flags with defaults like `:8080` and
`./data.db`. Maybe you want that. Maybe you want the program to refuse
to start without them. Say which:

```text
Add -addr and -db flags. Both are required: if either is empty, print
the usage and exit with status 2. Do not add default values for them.
```

The same applies to sample data, user names in seed scripts, and
configuration examples. If a value is not given, the rule is: ask, or
leave it empty. Snipbox puts this rule in its `CLAUDE.md`
([Chapter 12](12-claude-md-and-memory.html)), so you do not have to
repeat it in every prompt.

::: note
Claude's replies in this book are shortened examples. The wording is
different on every run, and the details of what it does may differ too.
What stays the same is the method: a precise prompt, then checking the
result.
:::

## Reading the reply

When Claude finishes, its last message says what it changed. Treat that
as a claim to check, not a fact:

- Did it run the command you named, and did it pass? The command and its
  output appear in the session.
- Look at the diff (`/diff` in the session, or `git diff` in a shell).
  Does it touch only what you expected?
- Did it mention anything it could not do, or a decision it made for
  you?

If something is wrong, say what, specifically, in the next prompt:
"The search is case-sensitive; it should not be", not "that's wrong".

## Prompt files

Prompts you use more than once belong in a file. Snipbox keeps them in
`prompts.txt`; the examples in this chapter are in
`exercises/10/prompts.txt`. In [Chapter 33](33-extending-claude-code.html)
you turn the most useful ones into skills, which you start with a slash
command.

## More on this chapter

One page goes deeper, with more examples and homework:

- [10a Prompt patterns](10a-prompt-patterns.html)

## Homework

::: homework
### Problem 1 — Find the missing parts

`exercises/10/homework/01-weak-prompts.txt` has five prompts. For each,
name which of the five parts (goal, context, constraints, definition of
done, how to verify) are missing.

### Problem 2 — Rewrite

Rewrite the five prompts from Problem 1 for Snipbox v1 (described in
[the Snipbox spec project](project-02-snipbox-spec.html)). Each rewrite
should have a goal, at least one constraint, a definition of done and a
verification command.

### Problem 3 — Guesses

`exercises/10/homework/03-guesses.txt` has a prompt and the code Claude
wrote for it. List every value in the code that the prompt did not
specify. Then rewrite the prompt so that none of them is a guess.

### Challenge — Questions first

Write a prompt that asks Claude to interview you about a feature for
Snipbox: snippets that expire. List the questions you expect it to ask,
then compare with the list on the solutions page.
:::

Stuck or finished? Open the
[homework solutions page](10-writing-prompts-solutions.html).
