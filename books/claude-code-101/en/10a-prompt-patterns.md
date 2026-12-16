# 10a. Prompt patterns

[Chapter 10](10-writing-prompts.html) described what one good prompt
contains. After a few weeks with Claude Code you notice that most tasks
are one of a handful of kinds: a bug, a new feature, an unfamiliar part
of the code, a decision, a review, the end of a session. Each kind has a
prompt shape that works, and you can keep those shapes in a file and
reuse them.

This page collects seven patterns. Each one has the situation it is for,
the prompt, what a good reply contains, and how it goes wrong. All
prompts are in `exercises/10/practice/10a-patterns.txt`.

## Every pattern ends in a check

The Claude Code documentation gives one piece of advice above the
others: give Claude something it can run that comes back pass or fail.
That can be a test, the exit code of a build, a linter, a script that
compares output, or a screenshot next to a design. Put the command in
`CLAUDE.md` ([Chapter 12](12-claude-md-and-memory.html)) so that every
session knows it.

The second piece of advice is the other side of the first: ask for
evidence, not claims. "All tests pass" in a reply is a sentence. The
output of `go test ./...` in the session is evidence. Every pattern below
ends by naming the check and asking to see its result.

## 1. Reproduce, then fix

**When:** a bug report, a failing request, a wrong result.

The order matters. A fix written before the bug is reproduced fixes what
Claude thinks the bug is. A test that fails first proves that the bug
exists and, after the fix, that it is gone.

```text
Bug: searching for "  deploy " (with spaces, pasted from a chat) lists
nothing, although a snippet titled "Deploy notes" exists. Searching for
"deploy" works.

1. Write a handler test that reproduces this. Run it and show me that
   it fails.
2. Then fix the cause in the handler. Do not change the test.
3. Run go test ./... and show the output.
```

A good reply shows the test, the failing run, the fix and the passing
run, in that order. The failing run for this bug, from a copy of
Snipbox v1 with the trimming of `q` removed:

```text
--- FAIL: TestSearchIgnoresSurroundingSpaces (0.00s)
    search_spaces_test.go:19: search for "  deploy " did not list "Deploy notes"
FAIL
FAIL	example.com/snipbox	0.004s
FAIL
```

The test is `exercises/10/practice/10a-search_spaces_test.go`. Copy it
into the v1 module and it passes, because v1 trims the query.

How it goes wrong:

- **The test passes on the first run.** Then it does not reproduce the
  bug. Either the report is wrong or the test checks something else.
  Stop and find out which before anything is fixed.
- **The fix changes the test.** The prompt says not to. If Claude
  believes the test is wrong, it should say so and stop.
- **The fix is broader than the cause.** Trimming every form value in a
  middleware fixes this bug and changes behaviour elsewhere. Ask for the
  smallest change that makes the test pass.

## 2. Test first

**When:** a new behaviour whose result you can describe precisely.

This is the same idea for a feature: the tests describe the behaviour,
then the code is written to meet them.

```text
Feature: GET /snippets/{id}/raw sets Content-Disposition so the browser
downloads the snippet as <id>.txt when ?download=1 is given. Without the
parameter nothing changes.

First write the handler tests for both cases and run them; they must
fail. Show me the tests before you write the handler code. Then
implement it and run go test ./... and go vet ./...
```

The pause after the tests is deliberate. Reading three tests takes a
minute; reading them after the code is written takes longer, because
by then you also have to check whether the tests were shaped to fit the
code.

How it goes wrong: tests that check the implementation (a function was
called) instead of the behaviour (the header is there), or tests that
pass before the code exists because they test nothing.

## 3. Explore, then plan

**When:** a part of the code you do not know, or a change whose shape
you cannot see yet.

```text
I want to add tags to snippets later. Do not change anything now.
Read store.go, handlers.go and the templates, and tell me:
- how a snippet is stored and loaded, and which functions would change
- where the visibility check is and how a new query would get it
- what you would need to decide before writing a plan
Keep the answer under 40 lines.
```

Run it in plan mode, or say "do not change anything" as here. The last
line keeps the answer short enough to read; exploration replies grow
long without a limit. The answer is input for a plan
([Chapter 11](11-plan-mode-and-specs.html) and
[11a](11a-a-plan-line-by-line.html)), not a plan.

How it goes wrong: Claude starts proposing code. The exploration is
useful only when it describes what is there.

## 4. Options before code

**When:** there is more than one reasonable approach and the choice is
yours.

```text
Snippets should be able to expire. Give me two or three ways to do it
(for example a column and a filter in every query, a background job
that deletes, both). For each: what changes in the code, what happens to
existing data, what can go wrong. Recommend one and say why. No code.
```

A good reply makes the costs comparable: number of files, risk to
existing data, behaviour on failure. Ask for a recommendation; you can
disagree with it, but a reply without one often hides that the options
are not equal.

How it goes wrong: three options that are the same option with
different names, or a reply that writes code for all three.

## 5. Interview

**When:** you know roughly what you want and have not decided the
details. [Chapter 11](11-plan-mode-and-specs.html) used it for the whole
spec; it works for a single feature too.

```text
Interview me about snippet expiry until you could write the section of
spec.md for it. One question at a time. Do not propose values for
anything I have not decided. Then write the section to spec.md and
nothing else.
```

The documentation describes the same pattern: have Claude interview you
until it could write the spec, then write it to a file. The file is the
point. The next session, and the next prompt, read the decisions from
it instead of from your memory of the conversation.

How it goes wrong: questions with a suggested answer ("Should the
default be 30 days?"). That is a value proposed, not a question. Answer
with your own value, or with "no default".

## 6. Review my diff

**When:** before a commit, especially after a long session.

```text
Review the uncommitted changes (git diff) as a reviewer who did not
write them. Check: does each change belong to the task "add expiry to
snippets"? Any change to a test that makes it weaker? Any error that is
ignored? Any value that nobody decided? List findings with file and
line. Do not fix anything.
```

The session that wrote the code tends to agree with it. A fresh session
(`/clear`, or a second terminal) reads the diff without that history.
The built-in `/code-review` command also reviews in a separate subagent;
[Chapter 20](20-reviewing-code.html) covers both.

How it goes wrong: "do not fix anything" is left out and the review
becomes a second round of changes that nobody reviewed.

## 7. Handoff note

**When:** the context is filling up, the session has drifted, or you
stop for the day ([Chapter 13](13-the-context-window.html)).

```text
Write handoff.md for the next session: the task, what is done (with
commit hashes), what is not done, decisions made and why, open
questions, and the exact command to check the current state. Facts
only; no plans that we did not agree on.
```

Then start a new session with `@handoff.md` and the next step.

How it goes wrong: a note that lists intentions as results ("search is
implemented") when the tests for it were never run. Check the note
against `git log` before you rely on it.

## Screenshots for visual work

For anything visible, a picture says more than a description. Paste a
screenshot into the prompt with Ctrl+V (Cmd+V in iTerm2, Alt+V on
Windows), drag the file in, or give its path:

```text
This is the snippet page at 320 px wide. The Delete button overlaps the
title. Fix the CSS so they stack. Change only static/style.css.
Then tell me which widths I should check.
```

The check here is a second screenshot, taken by you. [Chapter
23](23-the-interface.html) does this for Snipbox's header.

## Effort, not magic words

Old advice about prompts says to add "think step by step" or "think
hard". In Claude Code these are ordinary text. The documented control
for how much reasoning Claude spends is the effort level: `/effort` with
`low`, `medium`, `high`, `xhigh` or `max`. Raise it for a hard bug or a
large plan; leave it for routine edits. Effort costs usage, so it is a
setting to change on purpose, not to leave at the top.

::: note
Claude's replies in this book are shortened examples. Your replies will
use different words; check them for the parts listed under each pattern.
:::

## Combining patterns

Larger tasks chain the patterns. Snippet expiry, for example:
explore (3), options (4), interview (5) into spec.md, a plan in plan
mode, then for each step test first (2), and review my diff (6) before
each commit. A handoff note (7) if it runs over a day. Each prompt stays
small, and each step ends in a check you can see.

::: try-this
Copy `exercises/10/practice/10a-patterns.txt` into your own project and
replace the Snipbox details with yours. Keep the last line of each
pattern, the one that names the check.
:::

## Homework

::: homework
### Problem 1 — Which pattern

`exercises/10/homework/10a-01-situations.txt` describes six situations.
For each, name the pattern (or the chain of patterns) you would use, and
why.

### Problem 2 — A bug report

`exercises/10/homework/10a-02-bug-report.txt` is a bug report from a
Snipbox user. Write a reproduce-then-fix prompt for it.

### Problem 3 — Evidence or claim

`exercises/10/homework/10a-03-reply.txt` is the end of a reply from
Claude. Mark each sentence as evidence or claim, and write the follow-up
prompt that turns the claims into evidence.

### Challenge — Your own pattern

Find a kind of task you do at least once a week that none of the seven
patterns covers. Write its prompt with a *when*, a check and two ways it
can go wrong.
:::

Stuck or finished? Open the
[homework solutions page](10a-prompt-patterns-solutions.html).
