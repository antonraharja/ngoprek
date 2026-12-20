# 09a. A pull request in review

[Chapter 09](09-pull-requests.html) opened a pull request and merged it.
Between those two steps there is often more work: `main` moves on, a
reviewer asks for changes, the branch collects small fixes. This page
follows one pull request through that middle part.

```bash
bash exercises/09/practice/09a-open-pull-request.sh review
cd review/snipbox
git log --oneline --graph --all
```

    * e3c9ee2 Allow longer titles
    | * e7a8624 Describe the name limit
    | * 513879f Limit the name to 32 characters
    |/
    * 7407b2c Start Snipbox

The branch `limit-name` has two pushed commits. `main` got a commit of
its own after the branch was made. The remote is a folder on your disk,
and the hashes are the same as here.

::: note
As in Chapter 09, the `git` output on this page comes from real runs
against the practice remote. The `gh` commands and the GitHub pages were
not run for this book.
:::

## A size that can be reviewed

The best preparation for a review happens before it. A pull request is
easy to review when

- it does one thing, and the title says which,
- a reviewer can read the diff in one sitting,
- mechanical changes (a rename, a reformat, generated files) are in their
  own commit or their own pull request,
- the tests are in the same pull request as the code.

An agent makes it easy to miss the first two: it can change forty files
before lunch. Check the size before you open the pull request:

```bash
git diff --stat main...HEAD
```

If it is too large, split it. Because the first part is needed by the
second, the second pull request can use the first branch as its base:

```bash
gh pr create --base limit-name --title "Show the name limit in the form"
```

Its diff then shows only the second part. Merge the first one first;
afterwards check that the base of the second is `main`.

```text
This branch is too large for one review. Read git diff main...HEAD and
propose how to split it into two or three pull requests that each build
and pass the tests on their own. List the files for each. Do not change
anything yet.
```

## Drafts and checks

A **draft** pull request says: the work is visible, do not review it yet.
Tests still run on it.

```bash
gh pr create --draft --fill
gh pr checks            # state of the automated checks
gh pr ready             # out of draft
```

Review your own pull request before you ask anyone else to. On the "Files
changed" tab you see the diff without the surrounding code and without
the memory of the session, and mistakes show that you missed in the
editor.

## Main has moved on

The pull request was tested against the `main` of the day you branched.
GitHub shows a conflict if there is one, but two changes can also fit
together as text and still break each other. So bring the new `main` into
the branch and test again.

### With a merge

```bash
git fetch
git merge origin/main
git push
```

    *   b6f011b Merge branch 'main' into limit-name
    |\
    | * e3c9ee2 Allow longer titles
    * | e7a8624 Describe the name limit
    * | 513879f Limit the name to 32 characters
    |/
    * 7407b2c Start Snipbox

The existing commits keep their hashes, and a normal push is enough. The
"Update branch" button on GitHub does this by default.

### With a rebase

```bash
git fetch
git rebase origin/main
git push --force-with-lease
```

    * 3f074c6 Describe the name limit
    * 18c6b7d Limit the name to 32 characters
    * e3c9ee2 Allow longer titles
    * 7407b2c Start Snipbox

The history is a straight line, but both commits have new hashes. The old
ones are on the remote, so a normal push is rejected and you need
`--force-with-lease` ([Chapter 08a](08a-working-with-remotes.html)).

To prove that the rebase changed nothing in your commits, compare the old
and the new series:

```bash
git range-diff main origin/limit-name@{1} limit-name
```

    1:  513879f = 1:  18c6b7d Limit the name to 32 characters
    2:  e7a8624 = 2:  3f074c6 Describe the name limit

`=` means the same change; `!` marks a commit that differs.
`origin/limit-name@{1}` is where the remote branch was before the push.

| | Merge `main` in | Rebase on `main` |
|---|---|---|
| Commits others may have | Unchanged | Rewritten |
| Review comments on lines | Stay attached | Can be marked outdated |
| History of the branch | Has merge commits | Straight |
| Push | Normal | `--force-with-lease` |

A simple rule: rebase while the branch is only yours; merge once a review
has started or someone else pushes to it. If the project squashes on
merge, the branch's history disappears anyway, and merging costs nothing.

## Answering a review

A reviewer writes: "`nameOK` says `< 32`, the description says at most
32." The reviewer is right. There are two ways to send the fix.

**A new commit on top.** Commit and push. The reviewer can look at only
the new commit. This is the normal way, and the best one when the pull
request is squashed at the end.

**Into the commit it belongs to.** When the project keeps every commit, a
commit "fix review comment" is noise. Mark the fix as belonging to an
earlier commit:

```bash
git commit -a --fixup=HEAD~1
git log --oneline -4
```

    c28ffb4 fixup! Limit the name to 32 characters
    3f074c6 Describe the name limit
    18c6b7d Limit the name to 32 characters
    e3c9ee2 Allow longer titles

Push this, so that the reviewer sees it as a separate commit. After the
approval, let Git fold it in:

```bash
git rebase -i --autosquash main
git log --oneline -4
```

    292743e Describe the name limit
    eeb9260 Limit the name to 32 characters
    e3c9ee2 Allow longer titles
    7407b2c Start Snipbox

The rebase opens your editor with the plan already in the right order;
save and close it. Then push with `--force-with-lease`.

Answer every comment, also the ones you do not follow: "Done in c28ffb4",
or the reason why not. Let the person who wrote a comment decide when it
is resolved.

### With Claude

Read the comments yourself first. `gh pr view --comments` prints the
conversation. Then:

```text
Read the review comments on pull request 14 with gh. For each one, say
whether you agree, and what you would change. Do not edit yet.
```

A reviewer can be wrong, and so can Claude. Asking for an opinion before
the edit prevents the two most common failures: changing the code for
every comment without thinking, and fixing the named line but not the
same mistake two functions further down. After you have decided:

```text
Fix comments 1 and 3. For 1, check the other functions in name.go for the
same mistake. Run go test ./.... One commit per comment, message says
what was wrong. Do not push and do not reply on GitHub.
```

Write the replies yourself, or read them before they are sent. They go
out under your name.

`claude --from-pr 14` continues the session that created the pull request,
if you still have it.

## Reviewing someone else's

```bash
gh pr checkout 14
git log --oneline main..HEAD
git diff main...HEAD
go test ./...
```

An order that works:

1. The description: what should this do, and do I agree that it should?
2. The tests: what do they check, and what is missing?
3. The code, starting with the file that matters most, not with the first
   one in the alphabet.
4. What is *not* in the diff: a second place that needs the same change,
   the readme, a migration.

In the comments, say whether something must change or is only a
suggestion. A question ("what happens with an empty name?") is often
better than a claim.

If the review takes place while your own work is unfinished, use a
worktree ([Chapter 07b](07b-worktrees.html)). `/code-review 14` gives you
a second opinion ([Chapter 20](20-reviewing-code.html)). It does not
replace the first one.

## After the merge

With a squash merge, `main` gets one new commit. Here is the same thing
done by hand:

```bash
git switch main
git merge --squash limit-name
git commit -m "Limit the name to 32 characters (#14)"
git log --oneline
```

    6c122d6 Limit the name to 32 characters (#14)
    e3c9ee2 Allow longer titles
    7407b2c Start Snipbox

The branch's two commits are not in `main`; their content is, under a new
hash. Two consequences:

- Git does not know that the branch is merged. `git branch -d` can refuse,
  and `git branch --no-merged` still lists it.
- Do not continue on the old branch. The next pull request from it would
  contain the old commits again. Start a new branch from the updated
  `main`.

### Taking it back

If the merged change breaks something, undo it with a new commit on
`main`. The pull request page has a "Revert" button that opens a new pull
request. By hand, for a squash merge:

```bash
git revert --no-edit 6c122d6
```

    [main 8c1b77e] Revert "Limit the name to 32 characters (#14)"

For a merge commit, add `-m 1` ([Chapter 07a](07a-undoing-changes.html)).
Revert first and look for the cause afterwards: `main` works again in a
minute, and the fix can take the time it needs.

::: try-this
In the practice repository, update the branch once with a merge, look at
the graph, go back with `git reset --hard origin/limit-name`, and do it
again with a rebase. Run `git status` after each: which one can be pushed
normally?
:::

## Homework

Prompts for this page are in `exercises/09/practice/09a-prompts.txt`.

::: homework
### Problem 1 — The review comment

Build the practice repository under a new name. Fix the `< 32` mistake as
a fixup of the right commit, fold it in with a rebase on `main`, and push.
Show that the branch still has two commits and that the limit is right.

### Problem 2 — Merge or rebase?

Which way do you bring `main` into the branch, and why?

1. Your own branch, no pull request yet.
2. A pull request with eleven review comments. The project uses merge
   commits.
3. You and a colleague both push to the branch.
4. The project squashes every pull request.

### Problem 3 — Split it

`exercises/09/homework/09a-03-diffstat.txt` shows the size of a branch
that Claude produced in one session. Divide it into pull requests: which
files, in which order, with which base?

### Challenge — Review the reviewer

On a branch of your own, run `/code-review` and treat the result like
review comments from a colleague: for each finding, write agree or
disagree with a reason before you change anything. Count how many led to a
change.
:::

Stuck or finished? Open the
[homework solutions page](09a-a-pull-request-in-review-solutions.html).
