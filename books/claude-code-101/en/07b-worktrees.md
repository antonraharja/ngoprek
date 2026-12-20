# 07b. Worktrees

Branches keep two lines of work apart, but there is only one working
tree: to work on `fix-notes` you have to switch away from `main`. If the
work on the current branch is half done, you first have to commit or
stash it.

A **worktree** is a second working folder of the same repository, with
another branch checked out. You leave the first folder as it is and
continue in the second. This page is about the Git commands. How to use
worktrees for several Claude sessions is in
[Chapter 13a](13a-working-in-parallel.html) and
[Chapter 13b](13b-several-terminals.html).

## Creating one

```bash
git worktree add ../snipbox-fix -b fix-notes
git worktree list
```

    Preparing worktree (new branch 'fix-notes')
    HEAD is now at a886df6 Add search stub
    /home/ana/snipbox     a886df6 [main]
    /home/ana/snipbox-fix a886df6 [fix-notes]

The first argument is the folder to create. Put it next to the
repository, not inside it, or it appears as an untracked folder in
`git status`. (Claude Code's own worktrees are inside, in
`.claude/worktrees/`, which is why that path is in `.gitignore`.)

| Command | Branch in the new folder |
|---|---|
| `git worktree add ../fix -b fix-notes` | New branch `fix-notes`, from where you are |
| `git worktree add ../fix -b fix-notes main` | New branch `fix-notes`, from `main` |
| `git worktree add ../friendly friendly` | The existing branch `friendly` |
| `git worktree add ../fix` | New branch named after the folder, `fix` |
| `git worktree add --detach ../old v1.0.0` | No branch: the commit of a tag, to look at or build |

## Working in it

```bash
cd ../snipbox-fix
git status
```

Every Git command works as usual, for this folder's branch. The files,
the branch and the staging area are separate. The commits are shared: a
commit made here is visible from the main folder at once, without a push
or a fetch. So is everything else in the repository, including branches,
remotes and the stash list.

The connection is small. In the main folder, `.git` is a directory with
the whole repository. In a worktree it is a file with one line:

    gitdir: /home/ana/snipbox/.git/worktrees/snipbox-fix

That is why the worktree stops working if you delete or move the main
folder, and why you move a worktree with `git worktree move`, not `mv`.

### What is not in it

A new worktree contains only tracked files. Your `.env`, local database
and built program stay in the main folder. Copy what you need, or let the
program create it. A project with dependencies in the folder, such as
`node_modules`, needs its install command run again; Go keeps its modules
outside the repository, so Snipbox builds at once.

## One branch, one folder

A branch can be checked out in only one worktree. Otherwise a commit in
one folder would move the branch under the other:

```bash
git worktree add ../snipbox-2 main
```

    Preparing worktree (checking out 'main')
    fatal: 'main' is already used by worktree at '/home/ana/snipbox'

The same goes for `git switch` and for deleting the branch. In
`git branch`, a `+` marks a branch that is checked out in another
worktree:

      c-fix
    + friendly
    * main

To see the files of a branch that is in use elsewhere, add `--detach`.

## Removing it

When the branch is merged, or you give up on it:

```bash
git worktree remove ../snipbox-fix
git branch -d fix-notes
```

The first command deletes the folder, the second the branch. Removing the
folder does not delete commits. Git refuses when there are uncommitted
changes or untracked files:

    fatal: '../c-fix' contains modified or untracked files, use --force to delete it

Look at them with `git -C ../c-fix status` before you think about
`--force`. Ignored files do not stop the removal: a local database in the
folder is deleted without a word.

| Situation | Command |
|---|---|
| You deleted the folder by hand | `git worktree prune` removes the leftover record |
| You want it somewhere else | `git worktree move ../old ../new` |
| It is on a USB disk that is not always there | `git worktree lock <path>` protects it from `prune` |

## Branch, stash, worktree or clone?

| You want to | Use |
|---|---|
| Start a task, with nothing unfinished in the folder | A branch |
| Put half-finished work aside for a few minutes | `git stash`, or a WIP commit on its branch |
| Fix something urgent while a larger change is half done | A worktree |
| Run the old and the new version side by side | A worktree |
| Let a second Claude session edit | A worktree |
| Test that a fresh copy builds, without your local files | `git clone` into another folder |

A clone is a separate repository with its own branches and stashes. You
move commits between clones with push and fetch; between worktrees there
is nothing to move.

## With Claude Code

Claude Code can create the worktree and start a session in it:

```bash
claude --worktree fix-notes
```

This creates `.claude/worktrees/fix-notes/` on a new branch named
`worktree-fix-notes`. `-w` is the short form, and without a name Claude
Code generates one. `git worktree list` shows these worktrees like any
other, and the Git commands on this page work on them.

::: note
Claude Code reads a `.worktreeinclude` file (in `.gitignore` syntax) that
lists ignored files to copy into the worktrees it creates. Plain
`git worktree add` does not read it.
:::

::: try-this
Build a repository with `bash exercises/07/make-conflict.sh` and a new
folder name. Add two worktrees, each with a new branch. In each, add a
different new file and commit. Then, from the main folder, merge both
branches into `main`. No conflict should appear, because the branches
touched different files.
:::

## Homework

::: homework
### Problem 1 — An existing branch

Run `bash make-conflict.sh p1`. Check out `friendly` in a second folder
`../p1-friendly`. Show with one command which folder has which branch.
Then try to delete the branch `friendly` from the main folder, and
explain the message.

### Problem 2 — Choose

Branch, stash, worktree or clone? One sentence of reason each.

1. Claude is refactoring the store in your folder. A colleague asks you
   to check a bug on `main`.
2. Your folder is clean and you start a new feature.
3. You want to know whether the readme's install steps work for someone
   who has just downloaded the project.
4. You want to compare the page layout before and after a change in two
   browser tabs.

### Problem 3 — Clean up

In the repository from Problem 1, add a worktree `../p1-fix` with a new
file that is not committed. Then delete the folder `../p1-friendly` with
`rm -r`. Now bring the repository to a state where `git worktree list`
shows one line and only the branch `main` is left, without losing the new
file. Write down each command.
:::

Stuck or finished? Open the
[homework solutions page](07b-worktrees-solutions.html).
