# Part 2 project checklist

Tick each line yourself, with the command in brackets, not by asking
Claude.

## Local repository

- [ ] `git log --oneline` shows the first commit on `main`
- [ ] `.gitignore` is committed (`git show --stat` of the first commit)
- [ ] `go.mod` says `module example.com/snipbox`
- [ ] A built `snipbox` binary, a `.db` file and a `.env` file in the
      folder do not appear in `git status`

## GitHub

- [ ] The repository is private
- [ ] `git remote -v` shows `origin` with the GitHub address
- [ ] `git status` on `main` says "up to date with 'origin/main'" after
      `git fetch`
- [ ] `main` blocks force pushes and deletions
- [ ] `main` requires a pull request before merging

## The first pull request

- [ ] The branch `add-pr-template` has one commit with
      `.github/pull_request_template.md`
- [ ] The pull request description says what, why, and how it was
      checked, and every sentence in it is true
- [ ] The pull request is merged
- [ ] The branch is deleted locally (`git branch`) and on GitHub
      (`git branch -r` after `git fetch --prune`)
- [ ] Local `main` has the merge (`git log --oneline -3`)
