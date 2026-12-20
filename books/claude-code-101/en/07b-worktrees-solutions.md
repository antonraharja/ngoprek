# 07b. Worktrees — Homework solutions

## Problem 1 — An existing branch

**Worked solution.** Leave out `-b`, because the branch exists:

```bash
bash make-conflict.sh p1
cd p1
git worktree add ../p1-friendly friendly
git worktree list
git branch -d friendly
```

    Preparing worktree (checking out 'friendly')
    error: cannot delete branch 'friendly' used by worktree at '/home/ana/p1-friendly'

(Two of the lines are shown.) A branch that is checked out somewhere
cannot be deleted: the folder would be left without a branch. Remove the
worktree first.

**Common mistakes.**

- Adding `-b friendly`. Git answers that a branch with this name already
  exists.

## Problem 2 — Choose

**Worked solution.**

1. A worktree. Switching or stashing would change the files under
   Claude's session.
2. A branch. There is nothing to protect, and one folder is simpler.
3. A clone. A worktree shares your repository and its settings; a clone
   has only what was committed, like the folder of a new user.
4. A worktree, with a second server on another port.

## Problem 3 — Clean up

**How to think about it.** The deleted folder left a record, so `prune`
comes first. The new file is in no commit, so it must be saved before its
worktree goes.

**Worked solution.**

```bash
git worktree add ../p1-fix -b fix
echo "note" > ../p1-fix/new.txt
rm -r ../p1-friendly

git worktree prune
git -C ../p1-fix add new.txt
git -C ../p1-fix commit -m "Add a note"
git worktree remove ../p1-fix
git merge fix
git branch -d fix
git branch -D friendly
git worktree list
```

`-D` is needed for `friendly`, because its commit was never merged. The
problem asks for only `main`, so this is a decision to throw that commit
away. `git merge` makes the new file part of `main`.

**Common mistakes.**

- `git worktree remove --force ../p1-fix` because Git refused. The
  refusal was about the file you were told to keep.
