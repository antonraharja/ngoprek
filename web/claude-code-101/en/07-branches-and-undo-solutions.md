# 07. Branches — Homework solutions

The practice script is `exercises/07/make-conflict.sh`. Your hashes will differ from the ones shown.

## Problem 1 — Resolve a conflict

**How to think about it.** The task asks for both lines, so the
resolution keeps both sides, one after the other, and removes the three
marker lines.

**Worked solution.**

```bash
bash make-conflict.sh p1
cd p1
git merge friendly
```

Edit `greeting.go` to:

```go
package main

import "fmt"

func main() {
	fmt.Println("Snipbox is running")
	fmt.Println("Hi there, welcome to snipbox")
}
```

```bash
go run greeting.go
git add greeting.go
git commit --no-edit
git log --oneline --graph
```

    Snipbox is running
    Hi there, welcome to snipbox
    *   1bf4b37 Merge branch 'friendly'
    |\
    | * a2a32cc Make the greeting friendlier
    * | 84be4b3 Say that the server is running
    |/
    * 9e9dd52 Add greeting

Running the program before committing is the check that the resolution
compiles and does what was asked.

**Common mistakes.**

- Leaving `=======` or one of the arrow lines in the file. `go run` fails
  with a syntax error; `git diff --check` finds them before that.
- Running `git commit` before `git add`. Git refuses while the file is
  still marked as unmerged.

## Problem 2 — Where does the branch start?

**How to think about it.** A new branch starts at the commit you are on,
unless you name another one after the branch name.

**Worked solution.**

```bash
bash make-conflict.sh p2
cd p2
git switch friendly
git switch -c from-here
git switch -c from-main main
git log --oneline from-here
git log --oneline from-main
git branch -m from-here greeting-2
git switch main
git branch --no-merged
```

`from-here` has "Make the greeting friendlier" and "Add greeting".
`from-main` has "Say that the server is running" and "Add greeting". The
last command lists `friendly` and `greeting-2`: both contain the commit
that `main` does not have.

**Common mistakes.**

- Running `git branch --no-merged` while on `friendly`. It compares with
  the current branch, so the answer changes with where you are. `git
  branch --no-merged main` is the same from everywhere.

## Problem 3 — Edits on the wrong branch

**Worked solution.**

1. `git switch -c my-task`. The uncommitted edits come along, and `main`
   never had a commit.
2. Make a branch at the commit, then move `main` back:

   ```bash
   git switch -c my-task
   git branch -f main HEAD~1
   ```

   `git branch -f main HEAD~1` moves the name `main` to the commit before.
   You are on `my-task`, so no file changes. With the command from 07a it
   is `git branch my-task` while on `main`, then `git reset --hard HEAD~1`.
   Check with `git status` first: `--hard` also deletes uncommitted edits.

**Common mistakes.**

- `git reset --hard` before the branch exists. The commit is then only in
  the reflog.
- Doing this after a push. Then others may have the commit; revert it
  instead.

## Challenge — Same conflict, with Claude

**How to think about it.** Both sides of this conflict are valid
programs. Which message is "right" is a product decision, and the
repository does not record it. Claude can read the two commit messages
("Make the greeting friendlier" and "Say that the server is running") and
guess the intent of each, so a typical proposal keeps both ideas in one
line or two. That matches what Problem 1 asked for only if you tell it
what you want.

**Worked solution.** The information Claude was missing is the decision
itself: which message the program should print. The fix is to give it in
the prompt:

```text
Resolve the conflict in greeting.go so the program prints
"Snipbox is running" and then "Hi there, welcome to snipbox" on the
next line. Run go run greeting.go to check, then stop. Do not commit.
```

The general lesson: when a conflict is between two intentions, state the
intention you want. When it is mechanical (two imports added on the same
line, for example), Claude can resolve it from the code alone, and you
check the diff.
