# 08a. Working with remotes

[Chapter 08](08-github.html) connected a repository to GitHub and used
`push`, `fetch` and `pull`. This page shows what happens behind those
commands when two people, or you and an agent, work on the same
repository: remote-tracking branches, a rebase with a conflict, branches
that were deleted on the other side, the safe way to force a push, and
forks.

The practice script builds a remote and two clones in a local folder, so
nothing here needs a GitHub account:

```bash
bash exercises/08/practice/08a-two-clones.sh remotes
cd remotes/ana
```

Ana has one commit that she has not pushed. Budi has pushed a commit to
`main` and a branch `search`. Names and dates are fixed, so the hashes
below are yours too, until you make commits of your own.

## Three versions of main

There are three different things called `main`:

| Name | What it is | Moves when |
|---|---|---|
| `main` | Your local branch | You commit, merge, pull or reset |
| `origin/main` | Your note of where `main` was on the remote | You fetch, pull or push |
| `main` on the remote | The real one, on GitHub | Anyone pushes or merges a pull request |

Ana, before and after a fetch:

```bash
git status -sb
git fetch
git status -sb
```

    ## main...origin/main [ahead 1]
    From ../remote
       53b3a16..efa83d8  main       -> origin/main
     * [new branch]      search     -> origin/search
    ## main...origin/main [ahead 1, behind 1]

`ahead 1` means one commit to push. `behind 1` means one commit that you
do not have. Both together mean the branches have diverged. The first
line said nothing about `behind`, because Ana's note was old.

```bash
git log --oneline --graph --all
```

    * 0ccca2e Say which version is in progress
    | * c1145b6 Describe the search
    | * efa83d8 Update the status
    |/
    * 53b3a16 Add readme

## Looking before pulling

After a fetch, the new commits are on your computer but not in your
branch. Read them first:

```bash
git log --oneline main..origin/main     # what they have and you do not
git diff main...origin/main             # what they changed
```

```diff
-Status: planned
+Status: in development
```

Ana's own commit changed the same line. Now she knows that a conflict is
coming, before it happens.

## A rebase with a conflict

```bash
git pull --rebase
```

    Auto-merging readme.md
    CONFLICT (content): Merge conflict in readme.md
    error: could not apply 0ccca2e... Say which version is in progress
    hint: Resolve all conflicts manually, mark them as resolved with
    hint: "git add/rm <conflicted_files>", then run "git rebase --continue".
    hint: You can instead skip this commit: run "git rebase --skip".
    hint: To abort and get back to the state before "git rebase", run "git rebase --abort".
    Could not apply 0ccca2e... # Say which version is in progress

The file has the markers from [Chapter 07](07-branches-and-undo.html),
with one difference:

    <<<<<<< HEAD
    Status: in development
    =======
    Status: version 1 in progress
    >>>>>>> 0ccca2e (Say which version is in progress)

In a merge, `HEAD` is your side. In a rebase it is the other way round:
Git has put you on the remote's commit and replays yours on top. `HEAD`
is **their** version, and the lower part is **your** commit. Read the
text, not the position.

Edit the line into `Status: in development, version 1`, then:

```bash
git add readme.md
git rebase --continue
git push
```

    Successfully rebased and updated refs/heads/main.
    To ../remote.git
       efa83d8..0bc142c  main -> main

A rebase stops once per commit with a conflict, so with five commits it
can stop five times. `git rebase --abort` returns to the state before the
pull at any point. If the same conflict comes back again and again, abort
and use `git pull --no-rebase`: a merge asks only once.

::: warn
Do not let a session continue while a rebase is stopped. `git status`
then starts with "interactive rebase in progress", you are on no branch,
and new commits end up in the middle of the rebase. Finish or abort it
first, and tell Claude which of the two you want.
:::

## Branches on the remote

`git branch -r` lists the remote-tracking branches. To work on Budi's
branch, switch to its name without `origin/`:

```bash
git switch search
git branch -vv
```

    Switched to a new branch 'search'
    branch 'search' set up to track 'origin/search'.
      main   0bc142c [origin/main] Say which version is in progress
    * search c1145b6 [origin/search] Describe the search

`-vv` shows which remote branch each local branch is connected to. This
connection is the **upstream**. It is what `git push -u` sets, and what
`git pull` without arguments uses. A branch without brackets has never
been pushed. To set the upstream of an existing branch:
`git branch -u origin/search`.

### Deleted on the other side

Budi's pull request is merged and the branch deleted on GitHub. Your
clone does not notice, even after a fetch: `origin/search` stays in the
list. Ask for it:

```bash
git fetch --prune
git branch -vv
```

    From ../remote
     - [deleted]         (none)     -> origin/search
      main   0bc142c [origin/main] Say which version is in progress
    * search c1145b6 [origin/search: gone] Describe the search

`gone` marks local branches whose remote branch no longer exists. They
are the candidates for deleting. Git does not delete them for you,
because they may contain commits that were never pushed. To prune on
every fetch:

```bash
git config --global fetch.prune true
```

## Forcing a push, safely

After a rebase or `git commit --amend`, a branch that you already pushed
no longer matches the remote, and a normal push is rejected. On your own
branch, replacing the remote version is what you want. `--force` does it
without looking. `--force-with-lease` looks first: it only pushes if the
remote branch is still where your `origin/...` note says.

Budi amended a commit on a branch `feat`. In the meantime Ana had pushed
another commit to it:

```bash
git push --force-with-lease
```

    To ../remote.git
     ! [rejected]        feat -> feat (stale info)
    error: failed to push some refs to '../remote.git'

"Stale info" means that the remote has something you have not seen.
`--force` would have deleted Ana's commit.

The protection has a hole. Budi runs `git fetch`, does not read what came
in, and tries again:

```bash
git fetch
git push --force-with-lease
```

    From ../remote
       85c6f41..f504aa9  feat       -> origin/feat
    To ../remote.git
     + f504aa9...1527601 feat -> feat (forced update)

The note is now up to date, so the push goes through, and Ana's commit
`f504aa9` is gone from the branch. After a "stale info" rejection, look
before you push again: `git log feat..origin/feat`.

Some editors fetch in the background, which has the same effect. The rule
that does not depend on tools: rewrite only branches that nobody else
pushes to, and never `main`.

## Changing and adding remotes

```bash
git remote -v                          # names and addresses
git remote show origin                 # branches and what pull and push do
git remote set-url origin <address>    # the repository moved, or HTTPS to SSH
git remote add <name> <address>        # a second remote
```

### Forks

You want to change a project you cannot push to. On GitHub you make a
**fork**, your own copy of the repository, push a branch there, and open
a pull request from your fork to the original.

By convention `origin` is your fork and `upstream` is the original:

```bash
git clone git@github.com:ana/project.git
cd project
git remote add upstream https://github.com/someone/project.git
```

GitHub does not update your fork by itself. Before starting work:

```bash
git fetch upstream
git switch main
git merge --ff-only upstream/main
git push origin main
```

`--ff-only` refuses if your `main` has commits of its own. In a fork it
should have none: work on branches and keep `main` as a copy of the
original. `gh repo fork --clone` does the fork, the clone and both
remotes in one step.

::: note
The fork steps were not run against GitHub for this book.
:::

## What to tell Claude

Claude sees the same stale `origin/main` as you do, unless it fetches.
Start a session on a shared repository with:

```text
Run git fetch, then tell me how this branch compares with origin/main:
commits ahead, commits behind, and which files both sides changed. Do not
pull, merge or rebase.
```

And give it the limits for the rest of the session, or put them in
`CLAUDE.md` ([Chapter 12](12-claude-md-and-memory.html)):

```text
- Never push to main and never use git push --force.
- After a rebase of your own branch, stop and show me git status and the
  push command you want to run.
```

::: try-this
Build the practice folder again under a new name, open two terminals, one
in `ana` and one in `budi`, and play both people: push from one, watch
`git status` in the other before and after `git fetch`.
:::

## Homework

::: homework
### Problem 1 — Read the list

`exercises/08/homework/08a-01-branches.txt` shows the output of
`git branch -vv`. For each branch, say what state it is in and what you
would do next.

### Problem 2 — The same conflict, merged

Build the practice folder under a new name. This time combine Ana's and
Budi's commits with `git pull --no-rebase`. Resolve the conflict and push.
Compare the graph with the one after the rebase. Which side is `HEAD` in
the markers?

### Problem 3 — Force or not?

For each, say which push you use, or what you do instead:

1. You rebased your own branch `limit-name`. Nobody else uses it.
2. You amended the last commit on `main`, which is already pushed.
3. The push of your own branch fails with "stale info".
4. The push of `main` fails with "fetch first".

### Challenge — Keep a fork up to date

Without GitHub: use `remote.git` from the practice folder as "the
original", make a bare clone of it as "your fork", and clone the fork.
Add the original as `upstream`, push a new commit to the original from
`budi`, and bring it into your fork.
:::

Stuck or finished? Open the
[homework solutions page](08a-working-with-remotes-solutions.html).
