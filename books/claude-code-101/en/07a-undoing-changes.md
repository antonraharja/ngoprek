# 07a. Undoing changes

Every undo command in Git works on one of the three places from
[Chapter 06](06-git-basics.html): the working tree, the staging area or
the commits. This page goes through them one by one: `restore`, `clean`,
`commit --amend`, `revert`, `reset`, the reflog and `stash`.

`exercises/07/make-mess.sh` builds a practice repository with a bad
commit, an unwanted edit and a file to keep. Give it a folder name that
does not exist yet. Your hashes will differ from the ones shown.

## Which command for which place

Each undo command works on one of the three places from Chapter 6. Choose
the command by asking where the change you want to undo is.

| You want to undo | Command | Changes history? |
|---|---|---|
| An edit in the working tree, not staged | `git restore <file>` | No |
| A staged change (keep the edit) | `git restore --staged <file>` | No |
| A commit that others may already have | `git revert <commit>` | Adds a commit |
| The last commits, not pushed yet | `git reset <commit>` | Yes |
| An untracked file you do not want | `git clean` | No |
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

`git restore` can also take the file from an older commit, with
`--source`. The other files and the history stay as they are:

```bash
git restore --source=HEAD~1 limits.go
git status --short
```

     M limits.go

The old content is now an ordinary uncommitted change. Read `git diff`,
then commit it or drop it. Without `--source`, the file would come from
the staging area, which is normally the last commit.

### git clean

`git restore` does nothing for an untracked file: Git has no version to
go back to. When Claude leaves behind scratch files, list them first:

```bash
git clean -n
```

    Would remove ideas.txt

`-n` only shows what would happen. `git clean -f <file>` deletes one file,
`git clean -f` all of them, `-d` includes folders. Deleted untracked files
cannot be recovered with Git. Here the list contains `ideas.txt`, which
you want to keep, so the right next step is not to run `-f`.

Never add `-x` without reading the list: it also deletes *ignored* files,
such as `.env` and your local database.

### git commit --amend

For the last commit, if it is not pushed: replace it with a corrected
one.

```bash
git commit --amend -m "Tidy the limits"
```

    [main bac6c83] Tidy the limits
     Date: Sun Dec 20 08:02:23 2026 +0700
     1 file changed, 1 insertion(+), 1 deletion(-)

To add a forgotten file, stage it and run `git commit --amend --no-edit`.
Anything staged goes into the commit, so look at `git status` first. The
commit gets a new hash: it is a new commit in the place of the old one.

The examples that follow continue without these two steps.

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

If the later commits did touch the same lines, `revert` stops with a
conflict, which you resolve as in [Chapter 07](07-branches-and-undo.html)
and finish with `git revert --continue`. `git revert --abort` goes back.

A merge commit has two parents, and `revert` needs to know which side to
keep:

    error: commit 33b941b7bbaee9d88e6ca2f6f7e998a3a0bd5fad is a merge but no -m option was given.
    fatal: revert failed

`git revert -m 1 <commit>` keeps the side you merged *into*, normally
`main`, and takes out what the branch brought.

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

### Getting a deleted branch back

`git branch -D` deletes a branch with commits that exist nowhere else.
Git prints the hash when it does:

    Deleted branch idea (was dfa2d5d).

The commit is still there, like after a `reset`. Make a branch at that
hash, or find it with `git reflog` if the message has scrolled away:

```bash
git branch idea dfa2d5d
```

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
throw work away. [Chapter 14](14-permissions-and-settings.html)
shows how to deny such commands in the project settings.

Inside a session you also have `/rewind`, which takes back Claude's own
file edits without Git ([Chapter 05](05-why-version-control.html) compares
the two).

::: try-this
Run `bash exercises/07/make-mess.sh` with a new folder name. Commit the
edit to `notes.txt`, then remove that commit with `git reset --hard
HEAD~1`, and bring it back with the help of `git reflog`. Do it once here,
before you need it.
:::

## Homework

Make a new practice folder for each problem.

::: homework
### Problem 1 — Clean up the mess

Run `bash make-mess.sh p1`. Without losing `ideas.txt`:

1. Throw away the unwanted line in `notes.txt`.
2. Undo the "Tidy limits" commit, assuming it has been pushed.
3. Put `ideas.txt` aside with a stash, check that `git status` is clean,
   then bring it back.

Write down each command you used.

### Problem 2 — Pick the command

Which command fits, and why?

1. Claude added a `debug.log` file you do not want. It is untracked.
2. You staged `main.go` by mistake and want it unstaged, keeping the edit.
3. The last commit message has a typo. Not pushed.
4. A commit from last week, pushed, introduced a bug. Several commits
   came after it, in other files.
5. You ran `git reset --hard HEAD~3` and need one of those commits back.

### Problem 3 — One file from the past

Run `bash make-mess.sh p3`. Bring `limits.go` back to the version in the
first commit and commit that, without touching `notes.txt` and
`ideas.txt`. When is this better than `git revert`?

### Challenge — Deleted branch

In the same folder, commit `ideas.txt` on a new branch `idea`, go back to
`main`, and delete the branch. Git refuses `-d`; why? Delete it with `-D`,
then recover it without scrolling up to the hash.
:::

Stuck or finished? Open the
[homework solutions page](07a-undoing-changes-solutions.html).
