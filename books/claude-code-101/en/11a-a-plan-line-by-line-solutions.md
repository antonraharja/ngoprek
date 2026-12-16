# 11a. A plan, line by line — Homework solutions

The solution files are in `exercises/11/homework/solutions/`.

## Problem 1 — Read a plan

**How to think about it.** Use the questions from the chapter on every
line: what does it assume about the existing code, which value did
nobody decide, what was not asked for, how will it be tested. Then read
the plan once more for what is *missing*: a plan can be wrong by
omission.

**Worked solution.** `solutions/11a-01-problems.txt` has the full list.
The important ones:

- **Line 1, a comma-separated column.** It looks simple and makes every
  later step harder. A tag containing a comma breaks it, and filtering
  needs text matching. A `snippet_tags` table with one row per tag
  makes the filter exact and indexable.
- **Line 4, `LIKE` for a tag filter.** `?tag=go` matches `golang` and
  `mongo`. Worse, the plan does not say that the filter keeps the
  visibility check: a new query is where a private snippet can leak
  ([Chapter 22](22-adding-accounts.html)).
- **Lines 6 and 7, made-up rules.** Case sensitivity and the limits
  (20 tags, 50 characters) were not in the prompt. Cutting long tags
  changes input without telling the user.
- **Lines 8 and 9, scope creep.** A tag cloud and a change to search.
- **Line 10, "fix the tests".**
- **Missing:** can tags be changed after creation?

**Common mistakes.** Finding line 1 and stopping. A plan with one
structural problem usually has detail problems too, and they survive
into the next plan if nobody names them.

## Problem 2 — Commits

**How to think about it.** Order the commits so that each one adds
something the next one uses, and nothing visible appears before it
works. Storage first, then input, then display, then the feature that
depends on all three (the filter).

**Worked solution.** `solutions/11a-02-commits.txt`:

1. Table and store functions, with store tests. Users see nothing.
2. Form field, validation, saving on create. Tags are stored, not shown.
3. Display on the snippet page and in the list.
4. The `?tag=` filter, with the visibility and pagination tests.

Commit 4 is last because it is the riskiest (a new query), and because
by then there are real tags to filter.

**Common mistakes.** One commit per file (`store.go`, then
`handlers.go`...). The app does not work between those commits, so none
of them can be reverted alone.

## Problem 3 — The prompt behind the plan

**How to think about it.** Each problem in Problem 1 came from a
decision the prompt left open. Close it in the prompt, either with the
answer or with "ask me".

**Worked solution.** `solutions/11a-03-prompt.txt`:

```text
/plan Owners can add tags to a snippet when they create it. The home
page can filter by one tag with ?tag=. Work on the current code (v2).
- Store tags in their own table, not in a text column.
- The tag filter matches exact tags only, and keeps the visibility rules
  and pagination of the home page.
- Ask me about: case, allowed characters, limits on count and length.
  Do not choose these values yourself.
- Invalid input gives 422, as elsewhere. Do not shorten input.
- Only what is asked: no tag cloud, no change to search, no editing.
- Existing tests must pass unchanged. List the new tests in the plan.
- End with go vet ./... and go test ./...
```

Several of these lines are general rules (no defaults, 422, tests
unchanged). They belong in `CLAUDE.md`, so that only the feature-specific
lines stay in the prompt ([Chapter 12](12-claude-md-and-memory.html)).

## Challenge — Edit or reject

**How to think about it.** Check the plan against the request before
checking its details. The request: hide expired snippets. The plan:
delete them with a timer and a new subcommand.

**Worked solution.** Reject. The plan answers a different question, and
most of its lines follow from that. The message, in
`solutions/11a-04-answer.txt`, says what is wrong in one sentence and
restates the request with the constraints that the first prompt lacked.

Two details are worth noticing even when rejecting. Line 5 stores a
Unix timestamp, a third time format next to `created`'s text format.
Line 4 lets the author type any number of days, so 0, -1 and 100000 all
need rules. If you write the new prompt, close both: the format of
`created`, and a fixed list of choices.
