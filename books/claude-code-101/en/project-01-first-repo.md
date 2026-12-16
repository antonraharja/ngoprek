# Part 2 mini-project: The first repository

Snipbox, the app you build in the rest of the book, starts here as an
empty Go module in a Git repository, connected to GitHub, with a
protected `main` and one merged pull request. Nothing runs yet. What you
set up now is the safety net for every change Claude makes later.

::: note
As in Chapters 8 and 9, the GitHub steps were not run for this book.
:::

## What to build

1. A local repository `snipbox` with a Go module
   `example.com/snipbox`, a `.gitignore` and a `readme.md`, in one first
   commit on `main`.
2. A private GitHub repository with that commit, set as `origin`.
3. Branch protection for `main`: block force pushes, restrict deletions,
   require a pull request before merging.
4. A branch `add-pr-template` that adds `.github/pull_request_template.md`,
   opened as a pull request by Claude, reviewed by you, and merged.
5. A clean state at the end: local `main` equal to `origin/main`, the
   branch deleted in both places.

## Files

In `projects/01-first-repo/`:

- `projects/01-first-repo/dot-gitignore`: the `.gitignore` from Chapter 6.
  Copy it into the repository as `.gitignore`.
- `projects/01-first-repo/readme.md`: a readme to adapt. Fill in the
  license line, or leave it for Chapter 31.
- `projects/01-first-repo/pull-request-template.md`: the template from
  Chapter 9, for step 4.
- `projects/01-first-repo/prompts.txt`: the prompts for the steps that use
  Claude.
- `projects/01-first-repo/checklist.md`: what "done" means, line by line.

## Steps

### 1. The local repository (by hand)

```bash
mkdir snipbox
cd snipbox
git init
go mod init example.com/snipbox
```

Copy `dot-gitignore` in as `.gitignore` and `readme.md` as `readme.md`.
Then check that the `.gitignore` works before the first commit: create
the files it should hide, and look at `git status`.

```bash
touch snipbox.db .env
git status
```

Only `.gitignore`, `go.mod` and `readme.md` should be listed. Delete the
two test files, then commit:

```bash
rm snipbox.db .env
git add .gitignore go.mod readme.md
git commit -m "Start the snipbox module"
```

### 2. GitHub (by hand)

Log in with `gh auth login` (or set up an SSH key), then create the
private repository and push:

```bash
gh repo create snipbox --private --source=. --remote=origin --push
```

Do this step yourself rather than with Claude. It is the first time code
leaves your computer, and you should see each command.

### 3. Protect main (by hand, on GitHub)

In the repository settings, add a branch protection rule or ruleset for
`main`: block force pushes, restrict deletions, require a pull request
before merging. Leave "require approvals" off; you cannot approve your own
pull requests.

### 4. The branch (Claude)

Start Claude Code in the `snipbox` folder and use the first prompt from
`prompts.txt`. It asks Claude to create the branch, copy the template to
`.github/pull_request_template.md` and commit. Approve each command only
after reading it.

Check the result yourself:

```bash
git branch
git log --oneline main..add-pr-template
git show --stat HEAD
```

### 5. The pull request (Claude, then you)

Ask Claude for the title and description first, without pushing (second
prompt). Read them. Then let it push and run `gh pr create`.

On GitHub, open the pull request and read the "Files changed" tab. Since
`main` now requires a pull request, this is the only way the change can
reach `main`. Merge with "Squash and merge".

### 6. Clean up (by hand, or the last prompt)

```bash
git switch main
git pull
git branch -D add-pr-template
git fetch --prune
git branch -a
```

`git fetch --prune` removes `origin/add-pr-template` from your local list
once the branch is gone on GitHub. If GitHub did not delete it,
`git push origin --delete add-pr-template` does.

## Hints

- If `git status` lists the database or `.env` in step 1, the
  `.gitignore` is not in the repository root, or is named
  `dot-gitignore` still.
- If the first push is rejected, the GitHub repository was created with a
  README or a license. See the Chapter 8 solutions, Problem 1.
- If Claude pushes straight to `main` and the push is rejected, the
  protection works. Ask it to push the branch instead.

## What you cannot use yet

Claude Code's settings (Chapter 14) are not set up, so Claude asks before
every command. That is intended for this project: you see every Git and
`gh` command it runs. There is no `CLAUDE.md` yet; Chapter 12 adds one,
including the commit message convention from the readme.

## Done?

Go through `checklist.md`. Every line is checked with a command, not by
asking Claude whether it is done. Continue with
[Chapter 10](10-writing-prompts.html).
