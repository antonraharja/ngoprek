# 13a. Working in parallel

Chapter 13 kept one session's context small. This page is about running
more than one thing at a time: two sessions on two branches, a long
command in the background, subagents that search while the main session
waits, and side questions while Claude works.

Parallel work saves waiting time. It does not save review time: every
piece of parallel work ends as a diff that you read. And it costs more
tokens, because each session and each subagent has its own context.
Use it for tasks that are really independent.

## Two sessions in one folder

Two terminals, two `claude` sessions, one working folder: this does not
work well. Both sessions edit the same files. The tests that one session
runs see the half-finished edits of the other. `git status` and
`git diff` mix the two changes, so you cannot review or commit them
separately.

Each session needs its own copy of the files. Git has this built in.

## Git worktrees

A **worktree** is a second working folder for the same repository, with
its own branch checked out. The history is shared: a commit made in one
worktree is visible from the others at once, without a push.

In the Snipbox repository (v2), two small fixes from
[Chapter 23](23-the-interface.html), one worktree each:

```bash
git worktree add ../snipbox-utc -b utc-note
git worktree add ../snipbox-password -b password-bytes
git worktree list
```

```text
Preparing worktree (new branch 'utc-note')
HEAD is now at b602fae Snipbox v2
Preparing worktree (new branch 'password-bytes')
HEAD is now at b602fae Snipbox v2
/home/ana/snipbox          b602fae [main]
/home/ana/snipbox-password b602fae [password-bytes]
/home/ana/snipbox-utc      b602fae [utc-note]
```

Now open one terminal in `../snipbox-utc` and another in
`../snipbox-password`, and start `claude` in each. Each session sees
only its own folder and its own branch. [Chapter 13b](13b-several-terminals.html)
walks through this setup, tab by tab.

A branch can be checked out in only one worktree at a time. In the main
folder:

```bash
git switch utc-note
```

Output:

```text
fatal: 'utc-note' is already used by worktree at '/home/ana/snipbox-utc'
```

### What a new worktree does not have

A worktree gets the committed files of its branch, nothing else. Files
that `.gitignore` excludes stay where they were:

```bash
git status --short --ignored
```

Output:

```text
!! .env
!! snipbox.db
```

```bash
git worktree add ../snipbox-feature -b feature
```

Output:

```text
Preparing worktree (new branch 'feature')
HEAD is now at 0612eea Merge branch 'password-bytes'
```

```bash
ls -a ../snipbox-feature
```

Output:

```text
. .. .git .gitignore app.go auth.go go.mod go.sum handlers.go handlers_test.go main.go static store.go store_test.go templates
```

No `.env`, no database. For Snipbox that is good: each worktree runs
with its own `-db` file, so two servers do not share one database. They
cannot share a port either. Run them with different addresses, for
example `-addr localhost:4001` in the second worktree.

## Claude Code's worktree option

Claude Code can create the worktree for you:

```bash
claude -w utc-note          # or: claude --worktree utc-note
```

This creates `.claude/worktrees/utc-note/` on a new branch
`worktree-utc-note` and starts the session there. The name is optional;
without one, Claude Code makes one up. Details from the documentation:

- Add `.claude/worktrees/` to `.gitignore`, or the worktrees appear as
  untracked files in the main folder.
- By default the new worktree starts from the repository's default
  branch (`worktree.baseRef` set to `"fresh"`). Set it to `"head"` to
  start from the branch you are on.
- A file `.worktreeinclude` in the repository root, in `.gitignore`
  syntax, lists files to copy into each new worktree. Only files that
  `.gitignore` also excludes are copied.
- When you leave the session cleanly, a worktree created without a name
  is removed; for a named one, Claude Code asks.
- `claude --worktree "#1234"` starts a worktree from pull request 1234.

`exercises/13/practice/13a-dot-worktreeinclude` is an example for
Snipbox. It copies a small development database and deliberately not
`.env`: worktrees are created and deleted without anyone looking inside
them, which is a poor place for secrets.

`exercises/13/practice/13a-worktrees.sh` builds a small practice
repository with two worktrees, if you want to try the commands without
touching Snipbox:

```bash
bash exercises/13/practice/13a-worktrees.sh ~/practice-worktrees
```

## Commands in the background

Some commands take a while: `go test -race -count=3 ./...`, a benchmark,
the server itself. While one runs, the session waits.

Press **Ctrl+B** while Claude is running a shell command or a subagent
to move it to the background. (In tmux, press it twice.) The session is
free again; the command keeps running. `/tasks` lists background
commands and subagents, shows their output, and stops them.

Background tasks stop when Claude Code exits. A server that should keep
running after the session belongs in your own terminal, or in a service
([Chapter 30](30-building-and-deploying.html)).

A typical use in Snipbox: start the server, move it to the background,
and let Claude test the change against it with `curl` in the same
session.

## Subagents

Chapter 13 used a subagent to search without filling the main context.
The built-in subagents include:

| Subagent | What it does |
|---|---|
| Explore | Read-only search of the codebase. You can ask for a quick, medium or very thorough search |
| Plan | Read-only research for plan mode |
| general-purpose | Any task, with tools |

Claude chooses a subagent by comparing the request with each
subagent's description. You can also name one: "Use the Explore
subagent to ...". Your own subagents ([Chapter 33](33-extending-claude-code.html))
are chosen the same way, which is why their description matters more
than their name. The documentation suggests phrases like "use
proactively" in a description for a subagent that Claude should pick
without being asked.

Two independent questions can go to two subagents:

```text
Use one subagent to find every place that writes a log line with
"security" as the message, and another to find every place that sets a
cookie. Each returns a list of file:line and the event or cookie name.
Do not read the files into this conversation.
```

Each subagent has its own context and returns a summary. The main
session gets two short lists instead of a dozen files.

Subagents that only read are safe to run side by side. Subagents that
*edit* have the problem of two sessions in one folder. A subagent
defined with `isolation: worktree` in its front matter works in its own
worktree.

To run a whole session as one of your subagents, start it with
`claude --agent <name>`.

## Side questions while Claude works

`/btw` (Chapter 13) also works while Claude is busy. The answer comes
from the conversation so far, without tools, and is not added to the
history:

```text
/btw what is the difference between git worktree remove and deleting the folder?
```

If the question needs tools (reading files, running a command), press
**f** on the answer to fork it into a background subagent that has
them.

## When parallel work hurts

- **The tasks touch the same lines.** Two sessions renamed the same
  link. The merge:

  ```bash
  git merge raw-link-text
  ```

  Output:

  ```text
  Auto-merging templates/view.html
  CONFLICT (content): Merge conflict in templates/view.html
  Automatic merge failed; fix conflicts and then commit the result.
  ```

  Neither session knew about the other. Resolving it is a decision
  about the product, which is yours ([Chapter 07](07-branches-and-undo.html)).
- **One task depends on another.** A search page needs the search query
  in the store. Started side by side, the page is written against a
  function that does not exist yet.
- **A change touches everything.** A rename, a dependency upgrade, a
  reformat. Every other branch conflicts with it. Do it alone, merge it,
  and start the parallel work from the new `main`.
- **You are the bottleneck.** Three sessions finish in ten minutes;
  reading three diffs properly takes longer. Run as many as you can
  review, not as many as you can start.
- **Cost.** Each session and subagent uses tokens. Three sessions use
  your plan's limits about three times as fast. `/usage` shows it.
- **Shared resources.** A port, a database file, a test account on an
  external service. Give each worktree its own.

Before starting parallel sessions, write down the files each task will
change. If two lists overlap, the tasks are one task, or two in a row.

Claude Code also has agent teams, a coordinated group of sessions. They
are off by default; see the documentation before using them.

## Merging the work back

Each worktree ended with a commit on its own branch:

```bash
git log --oneline --all --graph
```

Output:

```text
* b62ffb8 Say bytes in the password label
| * 8b724c6 Show UTC after snippet times
|/
* b602fae Snipbox v2
```

Merge one branch at a time, in the main folder, and run the tests after
each merge. The two changes were each tested alone; together they have
never run:

```bash
git merge utc-note
```

Output:

```text
Updating b602fae..8b724c6
Fast-forward
 app.go | 2 +-
 1 file changed, 1 insertion(+), 1 deletion(-)
```

```bash
git merge password-bytes
```

Output:

```text
Merge made by the 'ort' strategy.
 templates/register.html | 2 +-
 1 file changed, 1 insertion(+), 1 deletion(-)
```

```bash
go test ./...
```

Output:

```text
ok  	example.com/snipbox	0.176s
```

Then clean up. `git worktree remove` deletes the folder and the
worktree's record; the branch stays until you delete it:

```bash
git worktree remove ../snipbox-utc
git branch -d utc-note
```

Output:

```text
Deleted branch utc-note (was 8b724c6).
```

Git refuses to remove a worktree with uncommitted changes, which
protects work you forgot about:

```bash
git worktree remove ../snipbox-password
```

Output:

```text
fatal: '../snipbox-password' contains modified or untracked files, use --force to delete it
```

Look at what is there before you reach for `--force`.

::: try-this
Run `bash exercises/13/practice/13a-worktrees.sh` with a new folder
name. Change the title in `app-title/page.html` and the footer in
`app-footer/page.html`, commit each, and merge both into `main` in
`app/`. Then change the same line in both and merge again.
:::

## Homework

::: homework
### Problem 1 — Which tasks in parallel?

`exercises/13/homework/13a-01-tasks.txt` lists seven Snipbox tasks.
Group them into tasks that can run in parallel worktrees, tasks that
must run alone, and tasks that must wait, with a reason for each.

### Problem 2 — A conflict from two sessions

`exercises/13/homework/13a-02-conflict.txt` shows the conflict from this
page. Decide which version is right, write the resolved line, and say
what should have happened before the two sessions started.

### Problem 3 — What to copy

A project has these untracked files: `.env` (API keys),
`dev.db` (test data, 2 MB), `notes/handoff.md`, `snipbox` (a built
binary) and `coverage.out`. Write a `.worktreeinclude` and explain each
decision.

### Challenge — Two sessions

On a copy of Snipbox v2, run two sessions with `claude -w`, one for the
UTC label and one for the password label from Chapter 23. Merge both,
run the tests, and remove the worktrees. Note how long the review took
compared with the sessions themselves.
:::

Stuck or finished? Open the
[homework solutions page](13a-working-in-parallel-solutions.html).
