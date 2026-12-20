# 06a. Reading history and staging in parts

[Chapter 06](06-git-basics.html) showed `git log`, `git diff` and
`git add`. This page goes further with each: finding one commit among
many, comparing any two versions, searching for the commit that broke
something, and committing only part of what changed in a file.

You need this more often with an agent than without one. Claude writes
commits faster than you read them, so a week later the history is the
place where you find out what happened.

Build the practice repository:

```bash
bash exercises/06/practice/06a-make-history.sh history
cd history
git log --oneline
```

    afbbbe5 Add a license line
    4034daa Rename title.go to validate.go
    27e248b Check the body length
    a92eb38 Say how to run it
    fa2d638 Add a tag limit
    ba614e7 Check the title length
    9eda333 Add readme
    7eb08bb Add size limits

The script uses fixed names and dates, so your hashes are the same as
here.

## Naming a commit

Most commands accept a commit in any of these forms:

| Form | Means |
|---|---|
| `fa2d638` | The commit with this hash |
| `HEAD` | The commit you are on |
| `HEAD~3` | Three commits before `HEAD` |
| `main`, `search` | The newest commit of the branch |
| `v1.0.0` | The commit of a tag ([Chapter 31](31-versions-and-releases.html)) |
| `A..B` in `git log` | Commits in `B` that are not in `A` |

## Filtering the log

```bash
git log --oneline --author=budi
```

    4034daa Rename title.go to validate.go
    fa2d638 Add a tag limit
    ba614e7 Check the title length

```bash
git log --oneline -- readme.md
```

    afbbbe5 Add a license line
    a92eb38 Say how to run it
    9eda333 Add readme

| Option | Shows |
|---|---|
| `-5` | The newest five |
| `--author=budi` | Commits by this author |
| `--since="2 days ago"`, `--until=...` | Commits in a period |
| `--grep=limit -i` | Commits whose *message* contains the word, in any case |
| `-S maxTags` | Commits that added or removed this *text in the code* |
| `-- <path>` | Commits that changed this file or folder |
| `-p` | The diff of each commit too |
| `--stat` | The changed files of each commit |
| `--graph --all` | All branches, as a drawing |

The options combine. `git log -p -S maxBody -- limits.go` shows each
commit that added or removed that text in that file, with its diff.

A renamed file looks younger than it is:

```bash
git log --oneline -- validate.go
git log --oneline --follow -- validate.go
```

    4034daa Rename title.go to validate.go

    4034daa Rename title.go to validate.go
    ba614e7 Check the title length

`--follow` continues through the rename, for one file at a time.

### The history of a few lines

`git blame` shows the last commit for each line. `git log -L` shows all
of them, for a range or from a pattern:

```bash
git log -L '/maxBody/,+1:limits.go' --oneline
```

```diff
fa2d638 Add a tag limit

diff --git a/limits.go b/limits.go
--- a/limits.go
+++ b/limits.go
@@ -5,1 +6,1 @@
-	maxBody  = 20000
+	maxBody  = 2000
7eb08bb Add size limits

diff --git a/limits.go b/limits.go
--- /dev/null
+++ b/limits.go
@@ -0,0 +5,1 @@
+	maxBody  = 20000
```

The commit is called "Add a tag limit", and it also changed the body
limit from 20000 to 2000. The message does not mention it. This is the
kind of change you look for when you review a commit made by an agent.

## Comparing two versions

`git diff` takes two commits, older first:

```bash
git diff --stat HEAD~3 HEAD
git diff --name-status HEAD~3 HEAD
```

     body.go                 | 5 +++++
     readme.md               | 2 ++
     title.go => validate.go | 0
     3 files changed, 7 insertions(+)
    A	body.go
    M	readme.md
    R100	title.go	validate.go

`A` is added, `M` modified, `D` deleted, `R100` renamed with 100 percent
the same content. Add `-- <path>` to limit the diff to one file.

After a long session with several commits, this is how you read the
result as one change: `git diff <commit before the session> HEAD`.

Options that make a diff easier to read:

- `-w` ignores changes in spaces and tabs, which hides a reformatting.
- `--word-diff` marks changed words inside a line, useful for prose.

## Finding the commit that broke it

`check.sh` in the practice repository stands for a test. It passes when
the body limit is 20000:

```bash
bash check.sh; echo $?
```

    1

It fails now, and it passed in the first commit. `git bisect` searches
between the two. It checks out a commit in the middle, you say whether it
is good or bad, and it halves the rest:

```bash
git bisect start
git bisect bad              # the current commit fails
git bisect good HEAD~7      # this one passed
```

    Bisecting: 3 revisions left to test after this (roughly 2 steps)
    [fa2d6381c41c226bbfe2ec59e02f02474a277579] Add a tag limit

Test this commit, answer `git bisect good` or `git bisect bad`, and
repeat. If a command can decide, let Git run it at each step. Exit status
0 means good, 1 means bad:

```bash
git bisect run bash check.sh
```

    running 'bash' 'check.sh'
    Bisecting: 0 revisions left to test after this (roughly 1 step)
    [ba614e713472050fb23562485cec11d3d7b0e93a] Check the title length
    running 'bash' 'check.sh'
    fa2d6381c41c226bbfe2ec59e02f02474a277579 is the first bad commit

End with `git bisect reset`, which takes you back to your branch.

In Snipbox the command is a test: `git bisect run go test ./...`. Seven
commits need three runs; a thousand need about ten. Bisect works when
each commit builds, which is one more reason for small, complete commits.
If the test is new and does not exist in old commits, keep it in a file
outside the repository and let a small script copy it in.

## Staging part of a file

You changed two things in one file and want two commits. `git add -p`
shows the changes hunk by hunk and asks about each:

```bash
git add -p readme.md
```

    (1/1) Stage this hunk [y,n,q,a,d,s,e,p,P,?]?

| Key | Meaning |
|---|---|
| `y` / `n` | Stage this hunk / leave it |
| `s` | Split it into smaller hunks |
| `e` | Edit the hunk by hand |
| `q` | Stop here |
| `?` | Explain all keys |

`s` works only when there are unchanged lines between the changes. Then
check both halves before you commit:

```bash
git diff --staged      # what goes into this commit
git diff               # what stays behind
```

The commit now contains a version of the file that never existed in your
folder, so it was never tested. For anything but comments and text, run
the tests on it: `git stash push --keep-index` puts the rest aside,
`git stash pop` brings it back ([Chapter 07a](07a-undoing-changes.html)).

Claude cannot answer the questions of `git add -p` the way you do in a
terminal. Ask for the result instead:

```text
The changes in readme.md are two topics: the title and the license line.
Make two commits. Show me git diff --staged before each one.
```

## Why is this file ignored?

A file does not appear in `git status` and you do not know why:

```bash
git check-ignore -v a.db
```

    .gitignore:1:*.db	a.db

The answer names the file, the line and the pattern. No output means that
no rule matches. `git status --ignored` lists all ignored files.

If Git keeps tracking a file although a rule matches, the file was
committed before the rule existed. `git rm --cached <file>` stops tracking
it and leaves it on disk.

## Asking Claude about the history

Claude reads history with the same commands, and it is good at
summarizing many commits. Ask for hashes, so you can check:

```text
Why is maxBody 2000 in limits.go? Find the commit that set it with
git log -S or git log -L. Give me the hash, the author, the old value,
and whether the commit message mentions the change. Do not edit anything.
```

A good answer contains a hash that you can open with `git show`. An
explanation without one may be a guess from the current code.

::: try-this
Run the bisect above by hand, without `run`. Before each answer, look at
`limits.go` and predict what `check.sh` will say.
:::

## Homework

All problems use the practice repository from this page.

::: homework
### Problem 1 — Find it

Answer with one command each:

1. Which commit introduced `maxTags`?
2. Which files did Budi's commits change?
3. What did the last commit change in `readme.md`?
4. Who wrote the first version of the code that is now in `validate.go`?

### Problem 2 — Fix what bisect found

The bad commit is "Add a tag limit". Bring the body limit back to 20000,
so that `check.sh` passes. Would `git revert fa2d638` be a good fix? Try
it with `git revert --no-commit fa2d638`, look at `git diff HEAD`, and
undo it with `git revert --abort`.

### Problem 3 — Two commits from one file

In `readme.md`, change the title line and the license line. Commit them
as two commits with `git add -p`. Did `s` split the hunk? If not, find
out why, and find another way.

### Challenge — Ask and check

Ask Claude the question about `maxBody` from this page in the practice
repository. Check each part of the answer with a Git command.
:::

Stuck or finished? Open the
[homework solutions page](06a-reading-history-solutions.html).
