# 13b. Several terminals, one repository — Homework solutions

The solution files are in `exercises/13/homework/solutions/`.

## Problem 1 — Which terminal, which folder?

**How to think about it.** Ask one question: will a second session edit
files while the first one does? If yes, it needs a worktree. Servers,
tests, reading and your own `git diff` do not.

**Worked solution.** `exercises/13/homework/solutions/13b-01-situations.txt`:

| Situation | Folder | Start |
|---|---|---|
| A watch the server log | Same | No session; `go run` in a second terminal |
| B second opinion on a diff | Same, after the first session's turn | `claude --permission-mode plan -n review` |
| C urgent fix during a refactoring | Worktree | `claude -w login-fix -n login-fix` |
| D question about the code | Same | `/btw` in the running session, or a second session in plan mode |
| E try another design from the same conversation | Worktree | Fork the session, then ask it to work in a worktree |
| F look at a colleague's pull request | Worktree | `claude -w "#1234"` |

**Common mistakes.**

- C in the same folder after `git stash`. The refactoring session is
  still running, and its files have changed under it.
- E with `--fork-session` alone. The conversation is copied; the files
  are not, so both sessions edit the same ones.

## Problem 2 — What happened?

**Worked solution.** `exercises/13/homework/solutions/13b-02-outputs.txt`:

1. The branch is checked out in a worktree. Work in that folder, or
   merge the branch into `main` without switching to it.
2. The worktree folder was deleted by hand. `git worktree prune`, then
   `git branch -d footer`.
3. Another server already uses port 4000, probably from another tab.
   Start this one with another address, for example
   `-addr localhost:4001`, and its own `-db` file.
4. The stash belongs to branch `title`, made in another worktree. Do not
   `pop` it here. Go to the worktree of `title` and run `git stash pop`
   there.

**Common mistakes.**

- Solving 3 by stopping whatever runs on the port. It may be the server
  another session is testing against.
- Using `git branch -D` for 2. It is refused as well: the problem is the
  worktree record, not an unmerged branch.

## Problem 3 — Plan the tabs

**How to think about it.** Two sessions edit, so there are two
worktrees. Two servers run, so there are two ports and two database
files. The merge needs a folder of its own, on `main`.

**Worked solution.** Before the first `claude -w`: run `claude` once in
the repository to accept the trust dialog, check that
`.claude/worktrees/` is in `.gitignore`, and push `main` or set
`worktree.baseRef` to `"head"`. Without the last step, the worktrees
start from the remote `main` and lack your newest commits.

| Tab | Folder | Command | Port | Database |
|---|---|---|---|---|
| 1 | `~/snipbox` | `claude -w header -n header` | | |
| 2 | `~/snipbox` | `claude -w download -n download` | | |
| 3 | `.claude/worktrees/header` | `go run . -addr localhost:4001 -db header.db` | 4001 | `header.db` |
| 4 | `.claude/worktrees/download` | `go run . -addr localhost:4002 -db download.db` | 4002 | `download.db` |
| 5 | `~/snipbox` | `git merge`, `go test ./...` | | |

Tabs 3 and 4 are opened after tabs 1 and 2 have created the folders.

**Common mistakes.**

- Starting the servers in `~/snipbox`. They run the code of `main`, and
  neither change is visible in the browser.
- One database for both. A test snippet made for one task confuses the
  other, and a schema change in one branch breaks the other.

## Challenge — Two tabs

There is no single answer. To find the closed session:
`claude --resume header`, from any folder of the repository. `claude -c`
finds it only from the worktree's own folder. The uncommitted edits are
still in the worktree, because closing a terminal does not remove it.

After the merges, `git worktree list` should show one line. If a
worktree is left, look inside with `git status` before
`git worktree remove`.
