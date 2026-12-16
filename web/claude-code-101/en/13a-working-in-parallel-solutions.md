# 13a. Working in parallel — Homework solutions

The solution files are in `exercises/13/homework/solutions/`.

## Problem 1 — Which tasks in parallel?

**How to think about it.** For each task, write down the files it
changes and what it needs to exist first. Tasks with separate file lists
and no dependency can run side by side. A task whose file list is
"everything" runs alone. A task that describes the others runs last.

**Worked solution.** `exercises/13/homework/solutions/13a-01-tasks.txt`:

| Task | Group | Reason |
|---|---|---|
| F upgrade sqlite | First, alone | Changes `go.mod` and `go.sum`; every other branch would need retesting against it |
| E rename `visibleSnippet` | Alone, before or after the parallel group | Touches every file that calls it, including `handlers.go` |
| A UTC in dates | Parallel | `app.go` date function and its tests |
| B header at 320 px | Parallel | `templates/base.html`, `static/style.css` |
| D download route | Parallel | `handlers.go`, one route line in `app.go`, a test |
| C Copy button | Wait: a question first | Needs JavaScript, which the rules exclude unless asked, and the Content-Security-Policy blocks inline scripts |
| G changelog | Last | Describes the merged result of all the others |

A and D both touch `app.go`, in different functions. Git merges changes
to different parts of a file without a conflict. If you want no risk,
run D after A; it costs little.

**Common mistakes.**

- Running the dependency upgrade beside the other tasks. Each branch
  passes its tests with the old version; the merged `main` has never
  been tested with the new one.
- Treating C as an ordinary task. It is a decision (allow JavaScript or
  not) disguised as a task. Parallel sessions do not make decisions
  faster.

## Problem 2 — A conflict from two sessions

**How to think about it.** Git found two edits to one line and cannot
know which one you want. Read both against what the code actually does.

**Worked solution.** `exercises/13/homework/solutions/13a-02-conflict.txt`.

1. The raw handler sends the body as `text/plain` without a download
   header, so the browser shows it. "plain text" is accurate; "download
   as text" is not. Which wording the app uses is your decision. Claude
   can point out the inaccuracy; it should not choose silently.
2. The resolved line:

   ```html
     - <a href="/snippets/{{.Snippet.ID}}/raw">plain text</a></p>
   ```

   Then `git add templates/view.html`, `git commit`, and run the tests.
3. Both tasks changed the raw link text. Listed by file before starting,
   they would both have said `templates/view.html`, line 5. That is one
   task, not two.

**Common mistakes.**

- `git checkout --theirs` or `--ours` on the whole file to make the
  conflict go away. On a one-line conflict it works; on a larger file it
  silently throws away the other side's changes.
- Asking Claude to "resolve the conflict" without saying which text is
  right. It will pick one and the decision is lost in the diff.

## Problem 3 — What to copy

**How to think about it.** Copy what a new worktree needs to build, run
and test, and that is safe to have in more folders. Leave out secrets,
build output and personal notes.

**Worked solution.**

```text
# .worktreeinclude
dev.db
```

| File | Copy? | Reason |
|---|---|---|
| `.env` | No | API keys in folders that are created and deleted without review. Set them in the environment instead |
| `dev.db` | Yes | Test data lets the new worktree run the server at once; each worktree gets its own copy, so they do not share a database |
| `notes/handoff.md` | No | About one task; a worktree is usually for another |
| `snipbox` | No | Build output; `go build` in the worktree makes its own from that branch's code |
| `coverage.out` | No | Output of a test run on another branch |

**Common mistakes.**

- Copying `.env` "so the tests pass". If tests need a secret, that is a
  problem with the tests; Snipbox's tests need none.
- Copying the binary. It was built from another branch and does not
  match the worktree's code.

## Challenge — Two sessions

There is no single answer; it depends on the tasks and on you. What to
compare in your notes: the time from starting the two sessions until both
were done, against the time for reading both diffs, merging, running the
tests after each merge and removing the worktrees. Parallel sessions pay
off for tasks that take Claude long and you little to review. When the
review is the long part, they save little.
