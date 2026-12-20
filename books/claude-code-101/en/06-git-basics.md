# 06. Git basics

This chapter covers the Git commands you use every day: creating a
repository, saving changes as commits, and reading what changed. By the
end you can do by hand everything Claude does when you ask it to commit,
and check that it did it right.

The outputs in this chapter come from a real repository. Your commit
hashes, dates and paths will differ.

## One-time setup

Every commit records a name and an email. Set them once per computer:

```bash
git config --global user.name "Ana"
git config --global user.email "ana@example.com"
git config --global init.defaultBranch main
```

The third line makes new repositories start on a branch called `main`.
Without it, older Git versions call the first branch `master`. Both work;
this book uses `main`, which is also what GitHub uses for new
repositories.

If you will push to GitHub (Chapter 8), use the email address of your
GitHub account, or the private `noreply` address GitHub offers in its
email settings. GitHub links commits to your account by that address.

## Three places a change can be

Git has three places where a version of a file can be:

1. The **working tree**: the files in the folder, as you and Claude edit
   them.
2. The **staging area** (also called the index): the changes you have
   chosen for the next commit.
3. The **repository**: the commits.

A change moves from the working tree into the staging area with
`git add`, and from the staging area into a commit with `git commit`. The
staging area lets you commit part of what changed. If Claude fixed a bug
and also reformatted three unrelated files, you can stage only the fix,
commit it, and deal with the rest separately.

## Creating a repository

Make a folder for Snipbox, turn it into a Go module and a Git repository:

```bash
mkdir snipbox
cd snipbox
git init
go mod init example.com/snipbox
```

Output:

    Initialized empty Git repository in /home/ana/snipbox/.git/
    go: creating new go.mod: module example.com/snipbox

`git init` creates a hidden `.git` folder. That folder *is* the
repository: every commit and branch lives there. Delete it and the
history is gone, although the files in the working tree stay.

## git status

`git status` is the command you will run most. It says which branch you
are on and what state each changed file is in:

```bash
git status
```

    On branch main

    No commits yet

    Untracked files:
      (use "git add <file>..." to include in what will be committed)
    	go.mod

    nothing added to commit but untracked files present (use "git add" to track)

**Untracked** means Git sees the file but has never stored it. Read the
lines in parentheses: Git tells you the next command.

Now add a `main.go`, build the program, and imagine the app has a
database and a file with a secret token, as Snipbox will have later:

```go
package main

import "fmt"

func main() {
	fmt.Println("snipbox")
}
```

```bash
go build -o snipbox .
```

With an empty `snipbox.db` and a `.env` file in the folder as well,
`git status` shows:

    On branch main

    No commits yet

    Untracked files:
      (use "git add <file>..." to include in what will be committed)
    	.env
    	go.mod
    	main.go
    	snipbox
    	snipbox.db

    nothing added to commit but untracked files present (use "git add" to track)

Three of these five files must never be committed.

## .gitignore

`snipbox` is the built program. It can be rebuilt from the source at any
time, it is large, and it is different on every operating system.
`snipbox.db` is your local data. `.env` holds a secret. A file called
`.gitignore` tells Git to act as if such files were not there.

Create `.gitignore` in the repository root. The file
`exercises/06/dot-gitignore` holds the version this book uses; copy it as
`.gitignore`:

```text
# Built program
/snipbox
/snipbox.exe

# Local databases, with SQLite's write-ahead log files
*.db
*.db-shm
*.db-wal

# Secrets and local settings. Keep an example file with fake values.
.env
.env.*
!.env.example

# Personal Claude Code files
CLAUDE.local.md
.claude/settings.local.json
.claude/worktrees/

# Test and coverage output
*.out
*.test
```

The rules:

- A line is a pattern. `*.db` matches every file ending in `.db`, in any
  folder.
- A leading `/` anchors the pattern to the folder of the `.gitignore`.
  `/snipbox` ignores the program in the root, but not a folder called
  `snipbox` deeper down.
- A leading `!` makes an exception. `.env.*` ignores `.env.production`,
  and `!.env.example` keeps `.env.example`, which holds the variable names
  with fake values so others know what to set.
- `#` starts a comment.

The Claude Code lines are personal files. `CLAUDE.local.md` holds your own
notes for Claude about this project, `.claude/settings.local.json` holds
permissions you approved for yourself (Chapter 14), and
`.claude/worktrees/` is where `claude --worktree` puts extra working
copies (Chapter 07b). The shared `CLAUDE.md` and `.claude/settings.json` are
committed; Chapter 12 and Chapter 14 explain them.

After saving `.gitignore`, `git status` shows:

    On branch main

    No commits yet

    Untracked files:
      (use "git add <file>..." to include in what will be committed)
    	.gitignore
    	go.mod
    	main.go

    nothing added to commit but untracked files present (use "git add" to track)

::: warn
`.gitignore` only affects files Git does not track yet. If a file was
already committed, adding it to `.gitignore` does not remove it from the
repository or from the history. Chapter 8 shows what to do when that file
holds a secret.
:::

## git add and git commit

Stage everything that is not ignored:

```bash
git add .
git status
```

    On branch main

    No commits yet

    Changes to be committed:
      (use "git rm --cached <file>..." to unstage)
    	new file:   .gitignore
    	new file:   go.mod
    	new file:   main.go

Then commit:

```bash
git commit -m "Start the snipbox module"
```

    [main (root-commit) 8f0b3c3] Start the snipbox module
     3 files changed, 23 insertions(+)
     create mode 100644 .gitignore
     create mode 100644 go.mod
     create mode 100644 main.go

`8f0b3c3` is the start of the commit's **hash**, a 40-character ID made
from its content. Any unique prefix of it, usually seven characters, can
be used to name the commit.

`git add .` stages everything in the current folder. To stage one file,
name it: `git add main.go`. Before `git add .`, run `git status` and read
the list. That is your last look before something goes into history.

## git diff

Change `main.go` so the program needs an argument:

```go
package main

import (
	"fmt"
	"os"
)

func main() {
	if len(os.Args) < 2 {
		fmt.Fprintln(os.Stderr, "usage: snipbox <name>")
		os.Exit(2)
	}
	fmt.Println("snipbox:", os.Args[1])
}
```

`git status` now says `modified:   main.go` under "Changes not staged for
commit". `git diff` shows the lines:

```bash
git diff
```

```diff
diff --git a/main.go b/main.go
index 93f5307..58571e5 100644
--- a/main.go
+++ b/main.go
@@ -1,7 +1,14 @@
 package main
 
-import "fmt"
+import (
+	"fmt"
+	"os"
+)
 
 func main() {
-	fmt.Println("snipbox")
+	if len(os.Args) < 2 {
+		fmt.Fprintln(os.Stderr, "usage: snipbox <name>")
+		os.Exit(2)
+	}
+	fmt.Println("snipbox:", os.Args[1])
 }
```

How to read it:

- `--- a/main.go` is the old version, `+++ b/main.go` the new one.
- `@@ -1,7 +1,14 @@` starts a **hunk**: the old lines 1 to 7 became the new
  lines 1 to 14.
- Lines starting with `-` were removed, lines with `+` were added, lines
  starting with a space are unchanged context.

After `git add main.go`, plain `git diff` prints nothing, because it
compares the working tree with the staging area, and they are now the
same. To see what is staged, use `--staged`:

```bash
git diff --staged --stat
```

     main.go | 11 +++++++++--
     1 file changed, 9 insertions(+), 2 deletions(-)

`--stat` gives a summary per file. Leave it out to see the lines.

| Command | Compares |
|---|---|
| `git diff` | working tree with staging area: what you have not staged |
| `git diff --staged` | staging area with the last commit: what will be committed |
| `git diff HEAD` | working tree with the last commit: everything since the last commit |

`HEAD` means the commit you are on. `HEAD~1` is the one before it,
`HEAD~2` the one before that.

::: try-this
After Claude's next change in any project, run `git diff --stat` first.
If the list of files surprises you, ask Claude why each file changed
before you read the lines.
:::

## Commit messages

A commit message has a **subject line**, a blank line, and an optional
**body**:

```text
Require a name argument

Print a usage line to stderr and exit with status 2 when no argument
is given, instead of printing an empty name.
```

To write a message with a body, run `git commit` without `-m`. Git opens
your editor; save and close it to commit. (Set the editor with
`git config --global core.editor "code --wait"` for VS Code, or `nano`,
`vim`, and so on.)

Conventions that most projects follow:

- The subject says what the commit does, in the imperative: "Add",
  "Fix", "Remove", as if completing the sentence "This commit will ...".
- The subject is short: around 50 characters, never more than about 72,
  because many tools cut it off.
- The body says *why*, and anything a reviewer could not see from the
  diff: the bug it fixes, the trade-off chosen, what was tested.
- One commit, one change. If the subject needs "and", it may be two
  commits.

Chapter 9 adds the conventions for pull requests.

## Reading history

`git log` lists commits, newest first:

```bash
git log
```

    commit 15cc46c05fff534d08bd9f0e1d64e7360dd9de66
    Author: Ana <ana@example.com>
    Date:   Tue Dec 1 09:20:00 2026 +0700

        Require a name argument

        Print a usage line to stderr and exit with status 2 when no argument
        is given, instead of printing an empty name.

    commit 8f0b3c37356e848eda7e89a4efcd8bcccaf7b86a
    Author: Ana <ana@example.com>
    Date:   Tue Dec 1 09:00:00 2026 +0700

        Start the snipbox module

Shorter, one line per commit:

```bash
git log --oneline
```

    15cc46c Require a name argument
    8f0b3c3 Start the snipbox module

`git show` shows one commit: its message and its diff. `--stat` lists the
files instead of the lines:

```bash
git show --stat HEAD
```

    commit 15cc46c05fff534d08bd9f0e1d64e7360dd9de66
    Author: Ana <ana@example.com>
    Date:   Tue Dec 1 09:20:00 2026 +0700

        Require a name argument

        Print a usage line to stderr and exit with status 2 when no argument
        is given, instead of printing an empty name.

     main.go | 11 +++++++++--
     1 file changed, 9 insertions(+), 2 deletions(-)

`git show <commit>:<file>` prints a file as it was in that commit, without
changing anything in the folder:

```bash
git show HEAD~1:main.go
```

```go
package main

import "fmt"

func main() {
	fmt.Println("snipbox")
}
```

Two more commands answer "where did this line come from?":

```bash
git log -S "os.Exit(2)" --oneline
```

    15cc46c Require a name argument

`-S` finds commits that added or removed the given text.

```bash
git blame -L 9,12 main.go
```

    15cc46c0 (Ana 2026-12-01 09:20:00 +0700  9) 	if len(os.Args) < 2 {
    15cc46c0 (Ana 2026-12-01 09:20:00 +0700 10) 		fmt.Fprintln(os.Stderr, "usage: snipbox <name>")
    15cc46c0 (Ana 2026-12-01 09:20:00 +0700 11) 		os.Exit(2)
    15cc46c0 (Ana 2026-12-01 09:20:00 +0700 12) 	}

`blame` shows, for each line, the last commit that changed it.

## What not to commit

Besides what `.gitignore` already covers:

- **Secrets**: passwords, API keys, tokens, private keys, connection
  strings with a password in them. Once pushed, assume they are public
  (Chapter 8).
- **Generated files** that the build can make again: binaries, coverage
  reports. Exception: `go.sum` is generated, but it is committed, because
  it pins the exact dependency versions.
- **Large binary files**: videos, datasets, database dumps. Git keeps
  every version forever, and the repository grows with each one.
- **Personal settings**: editor folders such as `.idea/` or a personal
  `.vscode/settings.json`, and the personal Claude Code files above.
  Shared editor settings that the whole team agrees on can be committed.

## Asking Claude to commit

Claude Code runs Git itself. The Claude Code quickstart uses prompts like
this one:

```text
Commit my changes with a descriptive message.
```

Claude then typically runs `git status` and `git diff` to see what
changed, stages files, writes a message from what it read, and runs
`git commit`. In the default permission mode it asks before running each
command, so you see every `git add` and `git commit` before it runs.
Chapter 14 shows how to allow some commands without asking.

A commit made by Claude is a normal commit. Check it the same way you
would check your own:

```bash
git show --stat HEAD
```

Look for:

1. **The right files.** Is anything there you did not expect: a database,
   a built binary, a `.env`, a test file Claude wrote for itself and
   forgot to delete? Is anything missing?
2. **An accurate message.** Claude writes the message from the diff and
   from the conversation. It can describe what you *asked for* rather than
   what the diff *does*, especially after a long session. Read the subject
   against the diff.
3. **One change.** If the session wandered across three topics, one big
   commit is hard to review and hard to revert. Ask for separate commits.

Claude Code may add a trailer line to the message naming Claude as
co-author. The `attribution` setting changes or hides it (Chapter 14 shows
where settings live). Whether you keep it is a project decision; some
teams want to see which commits an agent wrote.

More precise prompts give you more control. The file
`exercises/06/prompts.txt` collects these:

```text
Commit only main.go and go.mod. Leave the other changes unstaged.
```

```text
Stage the changes and show me the commit message you would use.
Do not commit until I say yes.
```

If a commit is wrong and you have not pushed it yet, Chapter 07a shows how
to fix it.

::: try-this
Make a small change to `main.go`, then ask Claude to commit it. Before you
approve the `git commit` command, read the message in the prompt. After
the commit, run `git show --stat HEAD` and compare.
:::

## More on this chapter

One page goes deeper, with more examples and homework:

- [06a Reading history and staging in parts](06a-reading-history.html)

## Homework

Files are in `exercises/06/homework/`.

::: homework
### Problem 1 — Read the status

`exercises/06/homework/01-status.txt` holds the output of `git status`.
For each file, write its state: untracked, modified but not staged,
staged, or ignored. One file is in two states at once; explain how. Then
write the commands that would put every change into the next commit.

### Problem 2 — Write a .gitignore

`exercises/06/homework/02-files.txt` lists the files in a Go project.
Write a `.gitignore` that keeps out every file that should not be
committed, and nothing else.

### Problem 3 — Write the message

`exercises/06/homework/03-change.diff.txt` holds a diff. Write a commit
message for it: subject and body.

### Problem 4 — Check Claude's commit

In a practice repository, make two unrelated changes (for example, change
the text that `main.go` prints, and add a line to a `readme.md`). Ask
Claude to commit them. Then answer with Git commands, not by asking
Claude: how many commits were made, which files are in each, and does
each subject match its diff?

### Challenge — Who changed it

In any repository with some history (one of your own, or a project you
clone), pick a line and find the commit that introduced it, using both
`git blame` and `git log -S`. Do they agree? When would they not?
:::

Stuck or finished? Open the
[homework solutions page](06-git-basics-solutions.html).
