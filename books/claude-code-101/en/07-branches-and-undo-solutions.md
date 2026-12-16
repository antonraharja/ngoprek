# 07. Branches and undo — Homework solutions

The practice scripts are `exercises/07/make-conflict.sh` and
`exercises/07/make-mess.sh`. Your hashes will differ from the ones shown.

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

## Problem 2 — Clean up the mess

**How to think about it.** Three problems, three places: the edit to
`notes.txt` is in the working tree (`restore`), the bad commit is pushed
history (`revert`), and `ideas.txt` is untracked (`stash -u`).

**Worked solution.**

```bash
bash make-mess.sh p2
cd p2
git restore notes.txt
git revert --no-edit HEAD
git stash push -u -m ideas
git status
git stash pop
```

    [main 872d678] Revert "Tidy limits"
     Date: Wed Dec 16 11:59:59 2026 +0700
     1 file changed, 1 insertion(+), 1 deletion(-)
    Saved working directory and index state On main: ideas
    On branch main
    nothing to commit, working tree clean
    Already up to date.
    On branch main
    Untracked files:
      (use "git add <file>..." to include in what will be committed)
    	ideas.txt

    nothing added to commit but untracked files present (use "git add" to track)
    Dropped refs/stash@{0} (e5be71615cb747f4913948eafea1f6143548d58c)

`grep maxBody limits.go` now shows `20000` again.

**Common mistakes.**

- Running `git stash` without `-u`. `ideas.txt` is untracked, so it stays
  in the folder and the working tree is not clean.
- Doing the stash *first*. `git stash -u` would also stash the unwanted
  edit to `notes.txt`, and it comes back with `pop`.
- `git reset --hard HEAD~1` for step 2. It fixes the local repository, but
  the problem says the commit is pushed.

## Problem 3 — Pick the command

**Worked solution.**

1. `rm debug.log`, or `git clean -n` to list untracked files and then
   `git clean -f debug.log` to delete it. `git restore` does not apply:
   Git has no stored version of an untracked file. If Claude keeps creating
   such files, add a line to `.gitignore`.
2. `git restore --staged main.go`. The edit stays in the working tree.
3. `git commit --amend`, which replaces the last commit with a new one and
   opens the editor with the old message. `git reset --soft HEAD~1` and a
   new commit does the same in two steps.
4. `git revert <hash>`. It works for a commit in the middle of the
   history; the later commits are in other files, so no conflict is
   expected.
5. `git reflog`, find the line of the commit, then `git reset --hard`
   to that entry (or `git switch -c rescue <hash>` to put it on a new
   branch without touching the current one).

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
