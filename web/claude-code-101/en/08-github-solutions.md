# 08. GitHub — Homework solutions

## Problem 1 — Connect

**How to think about it.** Three separate things have to work: your login
(Git can prove who you are), the remote (your repository knows the
address), and the push (the commits arrive).

**Worked solution.** With `gh`:

```bash
gh auth login
gh auth status
cd snipbox
gh repo create snipbox --private --source=. --remote=origin --push
git remote -v
```

With an SSH key and a repository created on the website:

```bash
ssh-keygen -t ed25519 -C "ana@example.com"
cat ~/.ssh/id_ed25519.pub      # paste into GitHub, Settings, SSH and GPG keys
ssh -T git@github.com          # proves the key works
git remote add origin git@github.com:ana/snipbox.git
git push -u origin main
```

Then open the repository page and check that the commits from Chapter 6
are there, with their messages.

**Common mistakes.**

- Creating the GitHub repository with a README. The first push is then
  rejected, because GitHub's copy has a commit yours does not. Fix it with
  `git pull --rebase origin main` and push again, or delete and recreate
  the empty repository.
- Pasting the private key (`id_ed25519`, without `.pub`) into GitHub.
  If that happened, delete the key from GitHub, delete both files, and
  make a new pair.

## Problem 2 — Read the status

**Worked solution.**

1. **Ahead by 2.** You have two commits that `origin` does not. Next:
   `git push`, after checking them with `git log origin/main..main`.
2. **Behind by 1, can be fast-forwarded.** `origin` has one commit you do
   not, and you have none it does not. Next: `git log main..origin/main`
   to read it, then `git pull`.
3. **Diverged, 2 and 1.** You have two commits `origin` does not, and it
   has one you do not. Next: `git pull --rebase` (or `--no-rebase` for a
   merge commit), resolve any conflict, then `git push`.
4. **Up to date, but a teammate pushed.** `git status` compares with what
   your repository last fetched, not with GitHub now. Next: `git fetch`,
   then `git status` again.

## Problem 3 — A pushed key

**How to think about it.** The key is public from the moment of the
push. Only actions at the payment provider protect you; everything in the
repository is cleanup.

**Worked solution.**

1. Revoke the key at the payment provider (and issue a new one).
2. Check the provider's logs for use of the key since yesterday.
3. Move the key to an environment variable; commit and push the code
   change.
4. Rewrite the history with `git filter-repo` and force-push: optional.
   It removes the key from future clones; it does not make the key secret
   again.

Cross out:

- **Delete the repository and create it again.** It does not reach the
  clones, forks and caches that already have the key, and it loses issues
  and pull requests. Revoking the key is what helps.
- **Add `config.go` to `.gitignore`.** `config.go` is source code that the
  program needs; the problem is one line in it, not the file. And
  `.gitignore` does nothing for a file that is already tracked.

## Problem 4 — Rejected

**Worked solution.**

```bash
git fetch
git log --oneline main..origin/main     # what the others pushed
git pull --rebase                       # replay your commits on top
git push
```

If the rebase stops with a conflict: fix the files, `git add` them,
`git rebase --continue`. `git rebase --abort` returns to where you were
before the pull.

**Common mistakes.**

- `git push --force`. It "works" by deleting the other commits from the
  remote.

## Challenge — Switch protocol

**Worked solution.**

```bash
git remote set-url origin git@github.com:ana/snipbox.git
git remote -v
```

    origin	git@github.com:ana/snipbox.git (fetch)
    origin	git@github.com:ana/snipbox.git (push)

Then `git fetch` to check that the SSH login works. Nothing else changes:
the history, the branches and `origin/main` are the same, only the
address used to reach them is new.
