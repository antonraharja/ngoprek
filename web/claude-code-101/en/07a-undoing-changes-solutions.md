# 07a. Undoing changes — Homework solutions

The practice script is `exercises/07/make-mess.sh`. Your hashes will
differ from the ones shown.

## Problem 1 — Clean up the mess

**How to think about it.** Three problems, three places: the edit to
`notes.txt` is in the working tree (`restore`), the bad commit is pushed
history (`revert`), and `ideas.txt` is untracked (`stash -u`).

**Worked solution.**

```bash
bash make-mess.sh p1
cd p1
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

## Problem 2 — Pick the command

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

## Problem 3 — One file from the past

**How to think about it.** You want the content of one file from a
commit, not the commit undone. That is `restore --source`.

**Worked solution.**

```bash
bash make-mess.sh p3
cd p3
git log --oneline
git restore --source=HEAD~2 limits.go
git commit -m "Restore the body limit" limits.go
```

    [main 965e316] Restore the body limit
     1 file changed, 1 insertion(+), 1 deletion(-)

Naming `limits.go` in the commit leaves the edit in `notes.txt` out. It is
still there, uncommitted.

This is better than `revert` when the bad commit also changed things you
want to keep, or when several commits changed the file and you want one
earlier version. `revert` is better when one commit is wrong as a whole,
because the history then says which commit was undone.

**Common mistakes.**

- `git commit -am`. It takes the unwanted line in `notes.txt` along.
- `git reset --hard HEAD~2`. It moves the whole repository back and
  deletes the uncommitted edit too.

## Challenge — Deleted branch

**Worked solution.** `-d` refuses because the commit is on no other
branch:

    error: the branch 'idea' is not fully merged

After `git branch -D idea`, the reflog of `HEAD` still has the commit:

```bash
git reflog
```

    965e316 HEAD@{0}: checkout: moving from idea to main
    dfa2d5d HEAD@{1}: commit: Add an idea
    965e316 HEAD@{2}: checkout: moving from main to idea
    965e316 HEAD@{3}: commit: Restore the body limit

```bash
git branch idea dfa2d5d
```

Use the hash rather than `HEAD@{1}`: the numbers move with every command
that moves `HEAD`.
