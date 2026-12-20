# 09a. A pull request in review — Homework solutions

## Problem 1 — The review comment

**How to think about it.** The mistake is in `name.go`, which the first
of the two commits added. That commit is `HEAD~1`.

**Worked solution.**

```bash
bash exercises/09/practice/09a-open-pull-request.sh p1
cd p1/snipbox
# edit name.go: return len(s) <= 32
git commit -a --fixup=HEAD~1
git rebase -i --autosquash main
git log --oneline main..limit-name
git show HEAD:name.go
git push --force-with-lease
```

`git log` lists two commits, with new hashes, and `name.go` has `<= 32`.

**Common mistakes.**

- `--fixup=HEAD`. The fix goes into the readme commit. The end result is
  the same, but the commit that adds the function is still wrong.
- A normal `git push` at the end, and after the rejection the `git pull`
  that the hint suggests. That brings the old commits back beside the new
  ones.

## Problem 2 — Merge or rebase?

**Worked solution.**

1. Rebase. Nobody has seen the commits, and the pull request starts on
   the current `main`.
2. Merge. A rebase can detach the comments from their lines, and the
   reviewers could not see what changed since they last looked.
3. Merge. A rebase would replace commits that your colleague has.
4. Either. The branch's history does not reach `main`. Merge is simpler,
   because no force push is needed.

## Problem 3 — Split it

**Worked solution.** `exercises/09/homework/solutions/09a-03-split.txt`:

| Pull request | Files | Base |
|---|---|---|
| Upgrade two dependencies | `go.mod`, `go.sum` | `main` |
| Let owners delete their snippets | store, handlers, `app.go`, template, style, tests, changelog | `main` |
| Rename variables in `auth.go` | Leave out: nobody asked for it | |

**Common mistakes.**

- Splitting by file type: one pull request for code, one for tests. The
  first one then arrives on `main` without tests.
- Keeping the rename because it is already done. A reviewer has to read
  48 changed lines of login code to find out that nothing changed.

## Challenge — Review the reviewer

There is no single answer. A finding you disagree with should have a
reason that refers to the code, such as "the caller checks this in line
40". "I do not think that matters" is not a reason yet.
