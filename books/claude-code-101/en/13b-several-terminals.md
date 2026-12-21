# 13b. Several terminals, one repository

[Chapter 13a](13a-working-in-parallel.html) explained why two sessions
that edit need two worktrees. This page is the daily routine: which
terminal does what, what the terminals share, how to open one tab per
task, and how to find your way back to each session.

"Terminal" here means any of these: a tab or window of your terminal
program, a pane in tmux, or the terminal panel of your editor. Git and
Claude Code do not see a difference. What matters is the folder each one
is in.

The Claude Code details were checked against version 2.1.353 and the
documentation at `https://code.claude.com/docs/en/worktrees` and
`https://code.claude.com/docs/en/sessions`.

## One session, several terminals

Start with the simplest setup. One Claude session, one folder, and more
terminals for yourself:

| Terminal | Runs | Why it is separate |
|---|---|---|
| 1 | `claude` | The session |
| 2 | `go run . -addr localhost:4000 -db snipbox.db` | The server keeps the terminal busy, and you want to see its log |
| 3 | Your shell: `git diff`, `git status`, `curl`, `sqlite3` | You check the work while Claude continues |

All three are in the same folder:

```bash
cd ~/snipbox
```

This needs no worktree, because only one session edits. After Claude
changes Go code, restart the server in terminal 2; `go run` does not
reload it.

### What the terminals share

| Shared by every terminal in the folder | Separate in each terminal |
|---|---|
| The files, saved or half-finished | The current directory |
| The branch that is checked out | Environment variables set with `export` |
| The staging area | The shell history in memory |
| Commits, stashes, `.git/config` | The Claude conversation and its context |

Two of these rows cause most of the surprises.

**The branch belongs to the folder, not to the terminal.** Switch in one
terminal and every other terminal in that folder has switched too:

```text
(terminal 3) $ git switch -c header
Switched to a new branch 'header'

(terminal 1) $ git branch --show-current
header
```

If Claude is working in terminal 1, its next edit and its next commit go
to `header`, and nobody told it. Do not switch branches in a folder where
a session is working.

**A variable set in one terminal does not exist in another.** If you run
`export SOME_KEY=...` in terminal 3, the session in terminal 1 does not
have it. Set it before you start `claude`, in the same terminal.

## Two sessions in one folder

A second session in the same folder is fine as long as it only reads.
Plan mode enforces that for file edits:

```bash
claude --permission-mode plan -n review
```

```text
Read the uncommitted changes with git diff. List problems by file and
line, most serious first. Do not change anything.
```

This is the fresh reviewer from [Chapter 10a](10a-prompt-patterns.html):
it has not seen the conversation that produced the code. Wait until the
first session is done with its turn, or the reviewer reads a half-written
change.

When both sessions edit, their changes end up in one working tree. Here
one session changed the heading of a page and another changed the footer.
The first one commits:

```bash
git commit -am "Change the heading"
```

Output:

```text
[main 642b823] Change the heading
 1 file changed, 2 insertions(+), 2 deletions(-)
```

```bash
git show --format= HEAD
```

Output:

```text
-<h1>Snippets</h1>
+<h1>Your snippets</h1>
 <p>No snippets.</p>
-<footer>Practice app</footer>
+<footer>Practice app, v2</footer>
```

(The diff header and unchanged lines are left out.) The commit says
"heading" and contains the footer too. Git did nothing wrong: `-a` means
every changed tracked file.

Two Git commands at the same moment in one folder can also collide:

```bash
git add page.html
```

Output:

```text
fatal: Unable to create '/home/ana/practice/app/.git/index.lock': File exists.

Another git process seems to be running in this repository, e.g.
an editor opened by 'git commit'. Please make sure all processes
are terminated then try again. If it still fails, a git process
may have crashed in this repository earlier:
remove the file manually to continue.
```

Usually the other command finishes and a second try works. Delete the
lock file only when you are sure no Git command is running in any
terminal, and do not let Claude delete it without asking you.

The rule: **one folder, one session that edits.** For a second one, make
a second folder.

## One tab per task

Two tasks from Snipbox v2, each in its own tab. Both start in the
repository's main folder:

```bash
# tab 1
cd ~/snipbox
claude -w utc-note -n utc-note
```

```bash
# tab 2
cd ~/snipbox
claude -w password-bytes -n password-bytes
```

`-w` creates the worktree and starts the session in it. `-n` names the
session; the name appears in the prompt box, in the terminal title and in
the `/resume` list, so you can tell the tabs apart. Use the same name for
both.

A third tab stays in the main folder, on `main`, without a session that
edits. You merge there:

```text
~/snipbox                                      main                      tab 3: you
~/snipbox/.claude/worktrees/utc-note           worktree-utc-note         tab 1: Claude
~/snipbox/.claude/worktrees/password-bytes     worktree-password-bytes   tab 2: Claude
```

### Before the first one

- **Accept the trust dialog.** Run `claude` once in the repository. In a
  folder you have not trusted yet, `claude -w` stops with an error.
- **Ignore the folder.** `.claude/worktrees/` belongs in `.gitignore`
  ([Chapter 06](06-git-basics.html)).
- **Push, or set the base.** By default the new worktree starts from the
  default branch *on the remote*. Commits on your local `main` that you
  have not pushed are not in it. Push first, or set this in
  `.claude/settings.json` to start from your current local commit:

  ```json
  {
    "worktree": {
      "baseRef": "head"
    }
  }
  ```

  Changes you have not committed are in neither case in the new worktree.

### Where am I?

With several tabs open, ask before you type a command that changes
something:

```bash
git rev-parse --show-toplevel
git branch --show-current
git worktree list
```

```text
/home/ana/snipbox/.claude/worktrees/utc-note
worktree-utc-note
/home/ana/snipbox                                  b602fae [main]
/home/ana/snipbox/.claude/worktrees/password-bytes b602fae [worktree-password-bytes]
/home/ana/snipbox/.claude/worktrees/utc-note       b602fae [worktree-utc-note]
```

Inside a session, start a line with `!` to run such a command yourself:
`! git branch --show-current`.

### Your own shell in a worktree

A worktree is an ordinary folder. To read a diff or run the server for
one task, open another tab and go there:

```bash
cd ~/snipbox/.claude/worktrees/utc-note
git diff
go run . -addr localhost:4001 -db utc.db
```

Give each server its own port and its own database file. With the same
port, the second server stops:

```text
listen tcp 127.0.0.1:4000: bind: address already in use
```

Write down which tab uses which port. Testing the old code on port 4000
while you believe you are looking at 4001 is an easy mistake.

### Moving a session that already runs

You started a session in the main folder and now want a second task
beside it. Either start the second task with `claude -w`, or ask the
running session to move:

```text
Work in a worktree called search-fix from now on.
```

Claude creates the worktree and continues there with the same
conversation. Do this before it edits anything: uncommitted changes do
not move with it.

## What worktrees still share

Separate folders, but one repository. These things are common to all
worktrees:

| Shared | What to watch for |
|---|---|
| Commits and branches | A commit in one tab is visible in the others at once. A branch can be checked out in only one of them |
| Stashes | There is one list for all worktrees |
| Permission rules saved with "don't ask again" | They are saved in the main folder's `.claude/settings.local.json` and apply in every worktree |
| Auto memory | One per repository. What Claude saves in one tab is loaded by later sessions in the others |

`CLAUDE.md` is a tracked file, so each worktree has the version of its
own branch. `CLAUDE.local.md` is normally ignored by Git, so it exists
only in the folder where you made it.

The stash list is the one that loses work. Stash in one worktree, and
the entry appears in another:

```text
(app-title)  $ git stash push -m "empty text"
Saved working directory and index state On title: empty text

(app-footer) $ git stash list
stash@{0}: On title: empty text
```

`git stash pop` in `app-footer` would apply the change meant for `title`.
With several worktrees you rarely need a stash at all: leave the changes
where they are and work in another folder. If you do, always use `-m`,
and read `git stash list` before `pop`.

## Getting changes from main

While tab 1 works, you merge the work of tab 2 into `main`. The branch in
tab 1 does not change by itself. Bring the new `main` in when the
session has committed and is waiting:

```bash
git merge main
```

Output:

```text
Updating c76f8d3..642b823
Fast-forward
 page.html | 4 ++--
 1 file changed, 2 insertions(+), 2 deletions(-)
```

No `git pull` or `fetch` is needed, because local `main` is in the same
repository. If you ran the merge yourself, tell Claude: "I merged main
into this branch. Read the files again before you edit them." Its
context still holds the old versions.

## Finding a session again

You closed a tab, or the computer restarted. The files are still in the
worktree, and the conversation is stored on disk.

| You want | Command |
|---|---|
| The last session of this folder | `claude -c`, run in that folder |
| A session by name, from any worktree of the repository | `claude --resume utc-note` |
| A list to choose from | `claude --resume`, then **Ctrl+W** to include all worktrees of the repository |
| To name a session that is already open | `/rename utc-note` |

`claude -c` looks at the folder you are in. In the main folder it does
not find the session that ran in a worktree tab, which looks as if the
conversation were lost. Use the name.

Do not open the same session in two terminals. Both write to the same
conversation record, and messages from one can be missing later. To try
a second direction from the same starting point, make a copy:

```bash
claude --resume utc-note --fork-session
```

That copies the conversation, not the files. If both copies will edit,
the copy needs its own worktree.

## tmux: terminals that survive

With tmux, several terminals live in one window, and they keep running
when you close the window or an SSH connection drops. It runs on macOS,
Linux and WSL, and is installed separately.

```bash
tmux new-session -s snipbox          # start, with the name "snipbox"
tmux attach -t snipbox               # come back later
```

Every tmux shortcut starts with **Ctrl+B**, then a key:

| Keys | Action |
|---|---|
| Ctrl+B, `c` | New window (a tab) |
| Ctrl+B, `n` / `p` | Next / previous window |
| Ctrl+B, `0` to `9` | Window by number |
| Ctrl+B, `,` | Rename the window |
| Ctrl+B, `%` | Split left and right |
| Ctrl+B, `"` | Split top and bottom |
| Ctrl+B, arrow key | Move to another pane |
| Ctrl+B, `d` | Detach: leave everything running |

Claude Code also uses Ctrl+B, to move a command to the background.
Inside tmux, press it twice.

`claude -w utc-note --tmux` creates the worktree and a tmux session for
it in one step. One difference, according to the documentation: in a
session started with `-w` alone, Claude Code blocks file edits and Git
commands aimed at the main folder. With `--tmux` that check is not
active.

`exercises/13/practice/13b-tmux-worktrees.sh` opens a tmux session with
one window per existing worktree of a repository:

```bash
bash exercises/13/practice/13b-tmux-worktrees.sh ~/snipbox snipbox
```

## Sessions without a terminal

A background session needs no tab at all:

```bash
claude --bg --name utc-note "Show UTC after every time in app.go. Run the tests. Do not commit."
claude agents             # list them and open one
claude logs utc-note      # recent output
claude attach utc-note    # open it in this terminal
```

Leave an attached session with Ctrl+Z; it keeps running. `claude stop
<id>` stops it. Before editing, a background session normally moves into
its own worktree under `.claude/worktrees/`. Closing the terminal does
not stop it; shutting the computer down does.

Use this after you are used to separate tabs. A session you cannot see
is also one whose questions and permission prompts you do not see until
you look at `claude agents`.

## Closing up

At the end of the day, before closing tabs:

1. In each tab: is the work committed, or is there a reason it is not?
2. Merge what is reviewed, one branch at a time, from the main folder,
   with the tests after each merge
   ([Chapter 13a](13a-working-in-parallel.html)).
3. Leave the session with `/exit`. For a worktree that Claude Code made,
   it asks whether to keep or remove it when there is work inside or the
   session has a name. **Remove deletes the folder, its branch and any
   uncommitted or unmerged work.** Files ignored by Git, such as a local
   database, go too and are not counted as work, so you get no warning
   about them.
4. `git worktree list` shows what is left.

If you deleted a worktree folder by hand, Git still has a record of it,
and the branch stays blocked:

```bash
git worktree list
```

Output:

```text
/home/ana/practice/app        642b823 [main]
/home/ana/practice/app-footer c76f8d3 [footer] prunable
/home/ana/practice/app-title  642b823 [title]
```

```bash
git branch -d footer
```

Output:

```text
error: cannot delete branch 'footer' used by worktree at '/home/ana/practice/app-footer'
```

```bash
git worktree prune -v
```

Output:

```text
Removing worktrees/app-footer: gitdir file points to non-existent location
```

```bash
git branch -d footer
```

Output:

```text
Deleted branch footer (was c76f8d3).
```

`git worktree remove` does both steps at once.

::: try-this
Build the practice repository from Chapter 13a with a new folder name:
`bash exercises/13/practice/13a-worktrees.sh ~/practice-tabs`. Open
three terminals, one each in `app`, `app-title` and `app-footer`.

1. In `app-title`, change the heading and commit. In `app`, run
   `git log --oneline --all` and find the commit.
2. In `app-footer`, change the footer and stash it. Run `git stash list`
   in `app-title`.
3. In `app`, merge `title`. In `app-footer`, run `git stash pop`, commit,
   and then `git merge main`.
:::

## Homework

::: homework
### Problem 1 — Which terminal, which folder?

`exercises/13/homework/13b-01-situations.txt` describes six situations.
For each, say whether the same folder is enough or a worktree is needed,
and how you start the session.

### Problem 2 — What happened?

`exercises/13/homework/13b-02-outputs.txt` shows four terminal outputs
from an afternoon with several tabs. Explain each one and give the
command that puts it right.

### Problem 3 — Plan the tabs

You have Snipbox v2, commits on local `main` that are not pushed, and two
tasks: fix the header layout and add a download route. You want to see
both running in the browser. Write down every tab: folder, command, port,
database file. Include what you do before the first `claude -w`.

### Challenge — Two tabs

Do Problem 3 for real on a copy of Snipbox v2. Close one tab in the
middle of the work without `/exit`, then find the session again by name.
Merge both branches and remove the worktrees.
:::

Stuck or finished? Open the
[homework solutions page](13b-several-terminals-solutions.html).
