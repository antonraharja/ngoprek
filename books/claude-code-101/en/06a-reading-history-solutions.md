# 06a. Reading history and staging in parts — Homework solutions

## Problem 1 — Find it

**Worked solution.**

1. `git log --oneline -S maxTags`

       fa2d638 Add a tag limit

2. `git log --oneline --name-only --author=budi`

       4034daa Rename title.go to validate.go
       validate.go
       fa2d638 Add a tag limit
       limits.go
       ba614e7 Check the title length
       title.go

3. `git show HEAD -- readme.md`, or `git diff HEAD~1 HEAD -- readme.md`:
   it added an empty line and `License: none yet.`
4. Budi, in `ba614e7`: `git log --follow -- validate.go`. Without
   `--follow` you see only the rename.

**Common mistakes.**

- `--grep=maxTags` for question 1. It searches messages, and no message
  contains the word.

## Problem 2 — Fix what bisect found

**How to think about it.** Look at everything the bad commit did. It
added a tag limit and a comment, and it changed the body limit. Only the
last part is wrong.

**Worked solution.** `git revert --no-commit fa2d638` gives:

```diff
 package main
 
-// Limits for one snippet, in bytes.
 const (
 	maxTitle = 100
-	maxBody  = 2000
-	maxTags  = 5
+	maxBody  = 20000
 )
```

The revert would also remove `maxTags`. So abort it and change the one
line:

```bash
git revert --abort
# edit limits.go: maxBody  = 20000
bash check.sh; echo $?
git commit -am "Restore the body limit to 20000 bytes"
```

`check.sh` now exits with 0.

**Common mistakes.**

- Reverting because bisect named the commit. Bisect says where the
  problem came in, not that the whole commit is wrong. If the commit had
  held one change, the revert would have been right.

## Problem 3 — Two commits from one file

**Worked solution.** `git add -p` shows one hunk, and the question has
`s` in its list. The title is in line 1 and the license in line 7, with
unchanged lines between them, so `s` splits it into two hunks. Answer `y`
for the title and `n` for the license, then:

```bash
git diff --staged
git commit -m "Change the title"
git commit -am "Decide on a license line"
```

If your two changes are in neighboring lines, `s` is not offered: there
is no unchanged line to split at. Then use `e` and delete the `+` line you
do not want (and turn its `-` line into a context line by replacing the
`-` with a space), or undo one change in the editor, commit, and make it
again.

## Challenge — Ask and check

What to check: `git show fa2d638` for the hash, the author (budi) and the
old value (20000). The message says "Add a tag limit", so it does not
mention the change. If Claude gave a *reason* for the new value, ask where
it read that. The repository does not contain one.
