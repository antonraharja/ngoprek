# 07. Branches and undo

Chapter 6 made a straight line of commits. This chapter adds two things
that make Git safe to work with: branches, which keep an experiment away
from `main`, and the commands that undo a change at each of the three
places from Chapter 6.

Two scripts build practice repositories, so you can break things on
purpose:

- `exercises/07/make-conflict.sh` builds a repository with two branches
  that changed the same line.
- `exercises/07/make-mess.sh` builds a repository with a bad commit, an
  unwanted edit and a file to keep.

Run them with Bash (macOS, Linux, WSL, or Git Bash on Windows), and give
each a folder name that does not exist yet:

```bash
bash make-conflict.sh conflict-practice
```

## Branches

A branch is a name that points at a commit. `main` is a branch. When you
commit, the branch you are on moves forward to the new commit; the other
branches stay where they are.

```bash
git switch -c search
```

    Switched to a new branch 'search'

`-c` creates the branch and switches to it. Without `-c`, `git switch`
moves to a branch that exists. `git branch` lists them; the `*` marks the
current one:

```bash
git branch
```

      main
    * search

Commits made now go on `search`. `main` does not see them until you merge.

A common way to work with Claude:

1. On `main`, with a clean working tree, create a branch for the task:
   `git switch -c add-search`.
2. Let Claude work. Commit as you go.
3. When the task is done and reviewed, merge into `main`.
4. If the task goes nowhere, switch back to `main` and delete the branch.

You can also ask Claude to do step 1: "Create a branch called
`add-search` and work there." Check with `git branch` that it did.

::: note
Branch names cannot contain spaces. Short names with hyphens are usual:
`add-search`, `fix-login-redirect`. Some teams add a prefix such as
`feature/` or the issue number.
:::

## Merging

Switch to the branch that should receive the changes, then merge the
other one into it:

```bash
git switch main
git merge search
```

    Updating 8e32779..a886df6
    Fast-forward
     limits.go | 1 +
     1 file changed, 1 insertion(+)

**Fast-forward** means `main` had no new commits of its own since
`search` started, so Git only moved the `main` label forward. No new
commit was needed.

When both branches have new commits, Git makes a **merge commit** with two
parents. If the two sides changed different lines, Git combines them by
itself. If they changed the same lines, you get a conflict.

Delete a branch after merging:

```bash
git branch -d search
```

    Deleted branch search (was a886df6).

`-d` refuses to delete a branch that is not merged. `-D` deletes it
anyway; use it to throw away a failed experiment.

## Conflicts

Build the practice repository and look at it:

```bash
bash make-conflict.sh conflict-practice
cd conflict-practice
git log --oneline --all --graph
```

    * e4cd434 Make the greeting friendlier
    | * 7173a1d Say that the server is running
    |/
    * 6dfcc5b Add greeting

`--graph` draws the branches. Both started at "Add greeting"; each changed
the same line of `greeting.go`. Merge:

```bash
git merge friendly
```

    Auto-merging greeting.go
    CONFLICT (content): Merge conflict in greeting.go
    Automatic merge failed; fix conflicts and then commit the result.

```bash
git status
```

    On branch main
    You have unmerged paths.
      (fix conflicts and run "git commit")
      (use "git merge --abort" to abort the merge)

    Unmerged paths:
      (use "git add <file>..." to mark resolution)
    	both modified:   greeting.go

    no changes added to commit (use "git add" and/or "git commit -a")

Git has written both versions into the file, between markers:

```go
func main() {
<<<<<<< HEAD
	fmt.Println("Snipbox is running")
=======
	fmt.Println("Hi there, welcome to snipbox")
>>>>>>> friendly
}
```

Between `<<<<<<< HEAD` and `=======` is your branch (`main`). Between
`=======` and `>>>>>>> friendly` is the branch you are merging. Resolving
means editing the file into what it should be, and deleting the three
marker lines. You can keep one side, the other, or write something that
uses both:

```go
func main() {
	fmt.Println("Snipbox is running. Welcome!")
}
```

Then mark it resolved and finish the merge:

```bash
git add greeting.go
git commit --no-edit
```

    [main 52a42f8] Merge branch 'friendly'

`--no-edit` keeps the message Git proposed. The graph now shows both lines
joining:

    *   52a42f8 Merge branch 'friendly'
    |\
    | * e4cd434 Make the greeting friendlier
    * | 7173a1d Say that the server is running
    |/
    * 6dfcc5b Add greeting

If you are not ready to resolve, `git merge --abort` puts everything back
as it was before the merge.

### Resolving with Claude

Claude can resolve conflicts. It reads the markers like you do, and it can
also read the commits on each side to understand what each change was for:

```text
git merge friendly stopped with a conflict in greeting.go. Read the
commits on both branches, explain what each side wanted, and propose a
resolution. Do not run git add or git commit; I will check first.
```

The last sentence matters. A resolution is a decision about which
behavior wins. Read Claude's version of the file and `git diff` before you
stage it. A conflict in code you do not understand is a reason to ask, not
to accept.

::: warn
After resolving, search the files for leftover markers before you commit:
`git diff --check` reports lines that still contain them. Before staging, it prints:

    greeting.go:6: leftover conflict marker
    greeting.go:8: leftover conflict marker
    greeting.go:10: leftover conflict marker

A `<<<<<<<` line in a Go file is a compile error, but in a template, a config file or a
Markdown file it can go unnoticed.
:::

## Undo: which command for which place

Each undo command works on one of the three places from Chapter 6. Choose
the command by asking where the change you want to undo is.

| You want to undo | Command | Changes history? |
|---|---|---|
| An edit in the working tree, not staged | `git restore <file>` | No |
| A staged change (keep the edit) | `git restore --staged <file>` | No |
| A commit that others may already have | `git revert <commit>` | Adds a commit |
| The last commits, not pushed yet | `git reset <commit>` | Yes |
| Work you want to put aside for later | `git stash` | No |

The practice repository from `make-mess.sh` has one of each problem:

```bash
bash make-mess.sh mess
cd mess
git status
```

    On branch main
    Changes not staged for commit:
      (use "git add <file>..." to update what will be committed)
      (use "git restore <file>..." to discard changes in working directory)
    	modified:   notes.txt

    Untracked files:
      (use "git add <file>..." to include in what will be committed)
    	ideas.txt

    no changes added to commit (use "git add" and/or "git commit -a")

```bash
git log --oneline
```

    7ec2754 Tidy limits
    9fc222a Add notes
    5b2fdeb Add size limits

### git restore

Throw away the edit to `notes.txt`:

```bash
git restore notes.txt
```

The file is back to the version in the last commit. This cannot be
undone: an edit that was never staged or committed is not stored
anywhere in Git.

This is the command for "Claude changed a file I did not want changed".
After a turn, `git status` lists the files; `git restore` the ones you
reject. With `git restore .` you reject every unstaged change in the
folder.

### git revert

The commit "Tidy limits" has a bug: it changed the body limit from 20000
to 20.

```bash
git show HEAD
```

```diff
     Tidy limits

diff --git a/limits.go b/limits.go
index c08cf69..be52c59 100644
--- a/limits.go
+++ b/limits.go
@@ -2,5 +2,5 @@ package main
 
 const (
 	maxTitle = 100
-	maxBody  = 20000
+	maxBody  = 20
 )
```

`git revert` makes a new commit that does the opposite:

```bash
git revert --no-edit HEAD
git log --oneline
```

    [main ea625be] Revert "Tidy limits"
     Date: Wed Dec 16 11:55:27 2026 +0700
     1 file changed, 1 insertion(+), 1 deletion(-)
    ea625be Revert "Tidy limits"
    7ec2754 Tidy limits
    9fc222a Add notes
    5b2fdeb Add size limits

The bad commit is still in the history, and so is its undoing. That is
the point: nobody who already has the bad commit needs to rewrite
anything. Use `revert` for anything that has been pushed. It also works
for an old commit in the middle of the history, as long as later commits
did not build on the same lines.

### git reset

`git reset` moves the current branch back to an earlier commit. The
commits after it disappear from the branch. What happens to their changes
depends on the option:

| Option | Branch moves back | Staging area | Working tree |
|---|---|---|---|
| `--soft` | yes | keeps the changes, staged | unchanged |
| `--mixed` (default) | yes | reset | keeps the changes, unstaged |
| `--hard` | yes | reset | **reset: the changes are gone** |

`--soft` is for "redo the last commit": fix the message, add a forgotten
file.

```bash
git reset --soft HEAD~1
git status --short
```

    M  limits.go

The change is still staged. Commit again with a better message.

The default, `--mixed`, is for "split the last commit": the changes are
back in the working tree, unstaged, and you can `git add` and commit them
in parts.

```bash
git reset HEAD~1
```

    Unstaged changes after reset:
    M	limits.go

`--hard` throws the changes away:

```bash
git reset --hard HEAD~1
```

    HEAD is now at b87d287 Add notes

::: warn
`git reset --hard` deletes uncommitted work in the working tree, with no
confirmation. And do not `reset` commits that you have already pushed:
the copy on the server still has them, and the next push is rejected or,
if forced, removes them for everyone else too. For pushed commits, use
`revert`.
:::

A commit removed by `reset` is not deleted at once. Say that in a fresh
`make-mess.sh` repository you ran `git reset --hard HEAD~2` and removed
both "Add notes" and "Tidy limits". `git reflog` lists every position the
branch has been at:

```bash
git reflog
```

    d9f762b HEAD@{0}: reset: moving to HEAD~2
    46b7291 HEAD@{1}: commit: Tidy limits
    c9a492c HEAD@{2}: commit: Add notes
    d9f762b HEAD@{3}: commit (initial): Add size limits

```bash
git reset --hard HEAD@{1}
```

    HEAD is now at 46b7291 Tidy limits

The reflog is local and its entries expire after some weeks, but for the
"I just reset the wrong thing" moment it is enough. Uncommitted changes
are not in the reflog; that is why you commit before large prompts.

### git stash

Stash puts the current changes aside and leaves a clean working tree. Use
it when you need a clean tree now (to switch branches, or to let Claude
start a task from a known state) and want your changes back later.

```bash
git stash push -u -m "notes draft"
```

    Saved working directory and index state On main: notes draft

`-u` includes untracked files, such as the new `ideas.txt`. Without it,
untracked files stay in the folder. `-m` names the stash.

```bash
git stash list
```

    stash@{0}: On main: notes draft

```bash
git stash pop
```

`pop` puts the changes back and removes the stash. If the files changed
in the meantime, `pop` can conflict like a merge; resolve it the same way.
Stashes are easy to forget. For anything you want to keep for more than an
hour, a commit on a branch is better.

## Asking Claude to undo

Claude knows these commands, and in the default permission mode it asks
before running each one, so you can read the command first. Some prompts:

```text
Undo your changes to handlers.go but keep the ones in store.go.
```

```text
The last commit has a bug. It is already pushed. Revert it.
```

The second prompt says "already pushed". That tells Claude which command
is right. Without it, Claude has to guess, or ask. Check the command it
proposes against the table above before you approve, and look twice at
any `reset --hard`, `push --force`, `clean -f` or `checkout .`: they
throw work away. Chapter 14 shows how to deny such commands in the
project settings.

## Worktrees

A branch lets you keep two lines of work apart, but there is only one
working tree: to work on `fix-notes` you have to switch away from `main`.
A **worktree** is a second working folder of the same repository, on
another branch:

```bash
git worktree add ../snipbox-fix -b fix-notes
git worktree list
```

    Preparing worktree (new branch 'fix-notes')
    HEAD is now at a886df6 Add search stub
    /home/ana/snipbox     a886df6 [main]
    /home/ana/snipbox-fix a886df6 [fix-notes]

Both folders share the same history. A commit made in one is visible from
the other. Remove the worktree when you are done:

```bash
git worktree remove ../snipbox-fix
```

Worktrees let two Claude sessions work at the same time without editing
the same files: one in each folder, each on its own branch. Claude Code
can create them itself:

```bash
claude --worktree fix-notes
```

This creates `.claude/worktrees/fix-notes/` on a new branch named
`worktree-fix-notes` and starts the session there. `-w` is the short form,
and without a name Claude Code generates one. That is why Chapter 6's
`.gitignore` has a line for `.claude/worktrees/`.

::: note
A new worktree contains only tracked files. Your `.env` and local
database are not copied. Claude Code reads a `.worktreeinclude` file (in
`.gitignore` syntax) that lists untracked files to copy into new
worktrees.
:::

::: try-this
Start two worktrees of a practice repository. In each, change a different
file and commit. Then, from the main folder, merge both branches into
`main`. No conflict should appear, because the branches touched different
files.
:::

## Homework

All problems use the two practice scripts. Make a new practice folder for
each problem. The prompts from this chapter are in
`exercises/07/prompts.txt`.

::: homework
### Problem 1 — Resolve a conflict

Run `bash make-conflict.sh p1`, then merge `friendly` into `main`.
Resolve the conflict so the program prints `Snipbox is running` and then,
on a second line, `Hi there, welcome to snipbox`. Finish the merge. Show
the graph with `git log --oneline --graph`.

### Problem 2 — Clean up the mess

Run `bash make-mess.sh p2`. Without losing `ideas.txt`:

1. Throw away the unwanted line in `notes.txt`.
2. Undo the "Tidy limits" commit, assuming it has been pushed.
3. Put `ideas.txt` aside with a stash, check that `git status` is clean,
   then bring it back.

Write down each command you used.

### Problem 3 — Pick the command

Which command fits, and why?

1. Claude added a `debug.log` file you do not want. It is untracked.
2. You staged `main.go` by mistake and want it unstaged, keeping the edit.
3. The last commit message has a typo. Not pushed.
4. A commit from last week, pushed, introduced a bug. Several commits
   came after it, in other files.
5. You ran `git reset --hard HEAD~3` and need one of those commits back.

### Challenge — Same conflict, with Claude

Run `bash make-conflict.sh p4` and merge. Ask Claude to propose a
resolution with the prompt from this chapter, without staging or
committing. Compare its proposal with yours from Problem 1. Then answer:
what did Claude need to know to make the "right" choice, that the
repository did not tell it?
:::

Stuck or finished? Open the
[homework solutions page](07-branches-and-undo-solutions.html).
