# 09. Pull requests

A **pull request** (PR) is a request to merge one branch into another,
with a page on GitHub where the change is shown, discussed, tested and
finally merged. Teams use pull requests so that no change reaches `main`
without someone looking at it. When you work alone with Claude, the
someone is you, and the pull request is still useful: it is a fixed place
to read the whole change at once, to run the tests on it, and, from
Chapter 32, to let Claude review it in GitHub Actions.

::: note
The GitHub steps in this chapter (opening, reviewing and merging pull
requests, issues, branch protection, `gh` output) were not run for this
book. They are described, and `gh` output is not shown. The `git`
commands and their outputs come from real runs against a practice remote
in a local folder, as in Chapter 8.
:::

## The flow

1. Start from an up-to-date `main`: `git switch main`, `git pull`.
2. Create a branch for one change: `git switch -c limit-name-length`.
3. Commit the change, in one or more commits.
4. Push the branch.
5. Open a pull request from the branch into `main`.
6. Review it: read the diff, run the tests, comment, push more commits.
7. Merge it.
8. Delete the branch, and update your local `main`.

Steps 1 to 4 are Git from Chapters 6 to 8. Pushing a new branch is the
same as pushing `main`:

```bash
git push -u origin limit-name-length
```

    To ../remote.git
     * [new branch]      limit-name-length -> limit-name-length
    branch 'limit-name-length' set up to track 'origin/limit-name-length'.

When you push a new branch to GitHub, the reply usually includes a
`remote:` line with a link to open a pull request for it.

## What the pull request contains

A pull request compares the branch with its base, `main`. Before opening
one, look at what it will show:

```bash
git log --oneline main..limit-name-length
git diff --stat main...limit-name-length
```

    6076bd0 Test the name length limit
    1526040 Limit the name to 32 characters
     main.go      | 10 +++++++++-
     main_test.go | 18 ++++++++++++++++++
     2 files changed, 27 insertions(+), 1 deletion(-)

Two dots and three dots mean different things:

- `main..branch` in `git log`: commits on `branch` that are not on `main`.
- `main...branch` in `git diff`: the changes on `branch` since it split
  off from `main`. This is what GitHub shows as the pull request's diff.
  It leaves out commits that arrived on `main` in the meantime, which are
  not part of your change.

## Opening the pull request

On GitHub, the repository page offers to "Compare & pull request" for a
recently pushed branch. Choose the base (`main`) and the branch, write a
title and a description, and create it.

With `gh`:

```bash
gh pr create --base main --title "Limit the name argument to 32 characters" --body-file pr.md
```

Without `--title` and `--body` or `--body-file`, `gh pr create` asks for
them. `--fill` takes the title and body from the commits. `--draft`
opens a draft pull request: visible, but marked as not ready for review
and not mergeable until you mark it ready.

### The description

The title is the commit subject of the whole change. The description is
for the reviewer, who knows less than you about why you did this. A
template, also in `exercises/09/pull-request-template.md`:

```markdown
## What

One or two sentences: what this pull request changes.

## Why

The problem it solves, or the issue it closes (Fixes #NN).

## How it was tested

- Commands run, for example `go test ./...`
- Manual checks

## Notes for the reviewer

Anything risky, anything left for later, anything you are unsure about.
```

Saved as `.github/pull_request_template.md` in the repository, GitHub puts
it into every new pull request's description field.

"How it was tested" is the section that matters most for code written by
an agent. "Claude said the tests pass" is not testing. Name the commands
*you* ran and what you checked by hand.

## Asking Claude to open the pull request

Claude Code opens pull requests with `gh pr create`. The quickstart's
example prompt is just:

```text
create a pr
```

Claude then looks at the branch, the commits and the diff, pushes the
branch if needed, writes a title and description, and runs `gh pr create`.
Claude Code links the session to the pull request it created, and
`claude --from-pr <number or URL>` finds that session again later, so you
can continue with the same context when review comments come in.

Give it more to work with:

```text
Push this branch and create a pr against main. Use the template in
.github/pull_request_template.md for the description. Under "How it
was tested", list only commands you actually ran in this session.
```

Then check what it wrote, on GitHub or with `gh pr view`. The usual
problems:

- The description lists the steps of the conversation instead of the
  change ("First I read handlers.go, then ...").
- It claims tests that were not run, or ran before the last edit.
- It leaves out something that matters to the reviewer, such as a schema
  change or a new dependency, because it was not the main topic of the
  session.

If you want to read the description before anything is pushed:

```text
Show me the pull request title and description you would use. Do not
push and do not create the pull request yet.
```

## Reviewing a pull request

On GitHub, the "Files changed" tab shows the diff. You can comment on a
line, suggest a change, and finish a review with "Comment", "Approve" or
"Request changes". To answer a review, commit on the same branch and push;
the pull request updates.

Reading a diff in the browser is not the same as running the code. Check
out the pull request locally:

```bash
gh pr checkout 14
go test ./...
```

`gh pr checkout` fetches the pull request's branch and switches to it;
`gh pr diff 14` prints its diff.

Claude can review a pull request too. Part 5 covers this properly; the
short version is that `/code-review` (alias `/review`) accepts a pull
request number:

```text
/code-review 14
```

and reports likely bugs in the change. Chapter 20 explains its levels and
how to read what it finds.

## Merging

GitHub offers three ways to merge a pull request, and a repository's
settings decide which are allowed:

| Method | What lands on `main` | Good for |
|---|---|---|
| Merge commit | All commits of the branch, plus a merge commit | Keeping every commit as it was |
| Squash and merge | One new commit with all the changes | Branches with "WIP" and "fix typo" commits |
| Rebase and merge | The branch's commits, replayed on top of `main`, no merge commit | Branches whose commits are already clean |

Squash and merge is a common choice when an agent did the work: the
branch may hold many small commits, and `main` gets one commit per pull
request, with the pull request's title as its subject.

After merging, clean up:

```bash
git switch main
git pull
git branch -d limit-name-length
```

GitHub can delete the remote branch with a button on the merged pull
request, or automatically if the repository setting is on. From the
command line:

```bash
git push origin --delete limit-name-length
```

    To ../remote.git
     - [deleted]         limit-name-length

::: note
After a squash merge, `git branch -d` may refuse to delete the local
branch, because its commits are not on `main` (the squashed commit is a
new one). Check that the pull request is merged, then use `git branch -D`.
:::

## Issues

An **issue** is a numbered note in the repository: a bug report, a
feature request, a task. Pull requests share the same numbering.

```bash
gh issue create --title "Long names break the layout" --body "..."
gh issue list
gh issue view 12
```

A commit message or pull request description that contains `Fixes #12`
(or `Closes #12`, `Resolves #12`) closes issue 12 when it is merged into
the default branch, and links the two.

Issues are useful input for Claude, because they hold the problem
statement in writing:

```text
Read issue 12 with gh issue view 12 and propose a plan. Do not change
any files yet.
```

Text in issues and pull request comments can be written by anyone who can
open one; on a public repository, that is anyone. Claude reads it as
input, and an instruction hidden in an issue is still just text from a
stranger. Read the issue yourself before you hand it to Claude, and keep
permission prompts on for commands that such a session proposes.

## Commit message conventions

Chapter 6 gave the basic rules: an imperative subject of around 50
characters, a blank line, a body that explains why. Some projects add
structure on top. A common one is **Conventional Commits**, which starts
the subject with a type:

```text
feat: let owners delete their snippets
fix: return 404 for a snippet id that is not a number
docs: describe the -db flag in the readme
```

Tools can then generate changelogs and decide version numbers from the
history (Chapter 31 talks about versions). Whether you use it is a
project decision. What matters is that the project has one convention and
that Claude knows it: write it in the project's `CLAUDE.md` (Chapter 12),
and Claude follows it when it commits.

## Protecting main

With a remote, `main` can be changed by a push from any clone, including
a push by Claude in a session where you approved `git push` without
reading it. GitHub's branch protection (in newer repositories, a
"ruleset") lets you set rules for `main` in the repository settings. The
useful ones:

- **Require a pull request before merging**: no direct pushes; every
  change goes through a pull request.
- **Require approvals**: a number of reviewers must approve. For a
  solo project this is not possible on your own pull requests; leave it
  off.
- **Require status checks to pass**: the tests from CI (Chapter 32) must
  be green before merging.
- **Block force pushes** and **restrict deletions**: nobody can rewrite or
  delete `main`. Turn these on in every repository.

For a solo project, "block force pushes", "restrict deletions" and, once
CI exists, "require status checks" give most of the protection. "Require a
pull request" is worth turning on as soon as Claude pushes for you: then a
mistaken push can only create a branch, not change `main`.

::: try-this
In a practice repository on GitHub, create a branch, commit a small
change, push it, and open a pull request with `gh pr create`. Merge it with
"Squash and merge". Then update your local `main` and look at
`git log --oneline`: how many commits did the branch become?
:::

## More on this chapter

One page goes deeper, with more examples and homework:

- [09a A pull request in review](09a-a-pull-request-in-review.html)

## Homework

Files are in `exercises/09/homework/`. Prompts for this chapter are in
`exercises/09/prompts.txt`.

::: homework
### Problem 1 — Write the description

`exercises/09/homework/01-branch.txt` holds the commits and the diff of a
branch. Write the pull request title and description, using the template
from this chapter.

### Problem 2 — Fix the messages

`exercises/09/homework/02-messages.txt` lists seven commit subjects from a
branch. Rewrite them.

### Problem 3 — Rules for main

Choose the branch protection rules for `main` in each case, and say why:

1. Your own Snipbox repository. Only you push. Claude opens pull requests
   for you. There is no CI yet.
2. A team of four. CI runs `go test` on every pull request. Claude in
   GitHub Actions comments on pull requests.

### Problem 4 — The whole flow

On your Snipbox repository from Chapter 8: create a branch, add a
`readme.md` that says what Snipbox is and how to run it, push, open a
pull request, merge it, and clean up both the local and the remote
branch. Write down every command.

### Challenge — Claude's description

Make a small change on a branch, then ask Claude to show you the pull
request title and description it would use, without pushing. Compare it
with the diff (`git diff main...HEAD`). Write down every claim in the
description, and mark each one as checked against the diff, checked by
running something, or not checked.
:::

Stuck or finished? Open the
[homework solutions page](09-pull-requests-solutions.html).
