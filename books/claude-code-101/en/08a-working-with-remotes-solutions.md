# 08a. Working with remotes — Homework solutions

## Problem 1 — Read the list

**Worked solution.** `exercises/08/homework/solutions/08a-01-branches.txt`:

| Branch | State | Next |
|---|---|---|
| `fix-header` | Deleted on the remote | Check the pull request is merged, then delete it |
| `main` | Behind by 3 | `git pull` |
| `raw-link` | Never pushed | `git push -u origin raw-link` |
| `search` | Ahead by 2 | `git push` |
| `tags` | Diverged | Look at `git log tags..origin/tags` first |

**Common mistakes.**

- Answering `tags` with `git push --force-with-lease` at once. After a
  fetch the lease is satisfied, whoever the two commits belong to.

## Problem 2 — The same conflict, merged

**Worked solution.**

```bash
git pull --no-rebase
# edit readme.md
git add readme.md
git commit --no-edit
git push
git log --oneline --graph
```

The graph shows a merge commit with two parents, and Ana's commit keeps
its hash `0ccca2e`. After the rebase there was a straight line and a new
hash. In the merge, `HEAD` is Ana's version, because she is on her own
branch and merges the remote into it.

**Common mistakes.**

- Finishing with `git rebase --continue`. No rebase is in progress; a
  merge ends with a commit.

## Problem 3 — Force or not?

**Worked solution.**

1. `git push --force-with-lease`. This is the case it is made for.
2. Do not push. Others may have the old commit. Take the amended commit
   back (`git reset --soft origin/main`) and commit the difference as a
   new commit on top.
3. Look at what arrived: `git fetch`, then
   `git log <branch>..origin/<branch>`. If it is work you do not know,
   bring it in with `git pull --rebase` before you push.
4. `git pull --rebase`, then a normal `git push`. Nothing needs to be
   forced.

## Challenge — Keep a fork up to date

**Worked solution.** In the practice folder:

```bash
git clone --bare remote.git fork.git
git clone fork.git mine
git -C mine remote add upstream ../remote.git

cd budi
echo "More" >> readme.md
git commit -am "Add a line"
git push
cd ../mine

git fetch upstream
git merge --ff-only upstream/main
git push origin main
```

`git log --oneline -1 origin/main` and `git log --oneline -1
upstream/main` now name the same commit.
