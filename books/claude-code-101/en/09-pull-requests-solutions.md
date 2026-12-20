# 09. Pull requests — Homework solutions

Solution files are in `exercises/09/homework/solutions/`.

## Problem 1 — Write the description

**How to think about it.** Read the commits for the story and the diff
for the facts. The diff shows a limit of 32 characters, counted with
`utf8.RuneCountInString`, an error message, exit status 2, and a test that
runs the program. The "why" is not in the diff; a real description would
take it from the issue or from you.

**Worked solution.** `exercises/09/homework/solutions/01-pr-description.md`:

```markdown
Title: Limit the name argument to 32 characters

## What

`snipbox` now rejects a name longer than 32 characters: it prints
"snipbox: name is longer than 32 characters" to stderr and exits with
status 2.

## Why

Names are shown in a fixed-width column later. A very long name broke
the layout, and nothing stopped it.

## How it was tested

- `go test ./...`: the new `TestLongNameRejected` runs the program with
  a 33-character name and checks the error.
- By hand: `go run . ana` prints `snipbox: ana`; a 32-character name is
  accepted.

## Notes for the reviewer

- The limit counts characters (runes), not bytes, so a name in a
  non-Latin script is not cut off early.
- The test runs `go run`, so it needs the Go toolchain and takes about a
  second. A faster test would call a function; that needs the check to
  move out of `main`, which is left for a later change.
```

**Common mistakes.**

- Repeating the diff in words ("adds a constant maxName, adds an if
  statement ..."). The reviewer has the diff.
- Leaving out the boundary: does 32 pass or fail? The description and the
  test should agree, and the reviewer should not have to work it out.

## Problem 2 — Fix the messages

**Worked solution.** `exercises/09/homework/solutions/02-messages.txt`
has one answer for each line. The pattern behind them:

- Messages that say nothing ("fix", "WIP", "Make it work") need the
  missing information: *what* was fixed. If you cannot tell from the
  subject, the reader of the history cannot either.
- Messages that name a file ("Updated handlers.go") should name the
  behavior that changed instead.
- Messages with "and" are often several commits. Split them, with
  `git reset HEAD~1` and staging in parts (Chapter 07a), before the pull
  request.
- Messages about the process ("changes requested by reviewer") should
  describe the change itself; the review conversation is on GitHub.

With a squash merge, only the pull request title ends up on `main`, so
the branch's messages matter less. They still matter during review,
when the reviewer reads commit by commit.

## Problem 3 — Rules for main

**Worked solution.**

1. **Solo, Claude opens pull requests, no CI.** Block force pushes and
   restrict deletions, so `main`'s history cannot be rewritten or lost.
   Require a pull request before merging, so a push by Claude (or by you,
   in a hurry) can only create a branch. Do not require approvals: you
   cannot approve your own pull request, and it would block every merge.
   No status checks, because there is no CI to report one.
2. **Team of four with CI.** All of the above, plus: require one or more
   approvals, and require the CI status check to pass. Consider "dismiss
   stale approvals when new commits are pushed", so an approval covers
   the final code. Claude's comments in GitHub Actions are reviews from a
   bot, not approvals from a team member; keep a human approval
   required.

## Problem 4 — The whole flow

**Worked solution.**

```bash
git switch main
git pull
git switch -c add-readme
# write readme.md
git add readme.md
git commit -m "Add a readme"
git push -u origin add-readme
gh pr create --base main --fill
# review and merge on GitHub (or: gh pr merge --squash)
git switch main
git pull
git branch -D add-readme            # -D, because the merge was a squash
git push origin --delete add-readme # if GitHub did not delete it
git log --oneline -3
```

**Common mistakes.**

- Forgetting `git pull` on `main` after merging. Your local `main` does
  not have the merge, and the next branch starts from old code.
- Deleting the local branch before the pull request is merged.

## Challenge — Claude's description

**How to think about it.** Every sentence in a description is a claim.
Some are checkable against the diff (what changed), some only by running
something (tests pass, behavior is right), and some not at all from the
repository (why it was needed).

**Worked solution.** A typical result for a small change has:

- Most "what" claims checked against the diff, and correct.
- A "tests pass" claim that you can only check by running `go test ./...`
  yourself on the final commit. If Claude ran the tests before its last
  edit, the claim was true then and may not be now.
- A "why" that Claude inferred from your prompt. It is only as good as
  what you told it.

The habit to keep: before you open a pull request that Claude wrote,
run the tests yourself on the final commit, and rewrite any sentence
you could not check.
