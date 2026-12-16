# 27. Secrets and dependencies — Homework solutions

The files are in `exercises/27/homework/solutions/`.

## Problem 1 — Everything in the history

**How to think about it.** `git grep` searches one tree, by default the
working tree. A secret that was removed in a later commit is not there
any more, but every commit before the removal still has it. You need to
search all commits, or ask Git which commits changed the number of
occurrences.

**Worked solution.** In the audit repository after the chapter (the
`.env` commit, the toolchain commit, and "Stop tracking .env"):

```bash
git grep -n sk-fake
```

    extras.go:13:const exportKey = "sk-fake-7c1e9a40b2d84f6e93a5c0d1"

Only the constant: `.env` is no longer tracked. Which commits added or
removed the string:

```bash
git log --all --oneline -S sk-fake
```

    96c38f3 Stop tracking .env
    9df1b7c Weekend: search highlight, sort, export, debug page, notifications, view counter

And which commits contain it, in which files, how often:

```bash
git grep -c sk-fake $(git rev-list --all)
```

    96c38f3b0283e4e45651d06a58bbd1ddbf6268f1:extras.go:1
    5dc5605b82f97759a372b3a790e88d8b3ed6cfa0:.env:2
    5dc5605b82f97759a372b3a790e88d8b3ed6cfa0:extras.go:1
    9df1b7c214748fe5b703d2aa8db740379e8fe584:.env:2
    9df1b7c214748fe5b703d2aa8db740379e8fe584:extras.go:1

`git rev-list --all` prints every commit reachable from any branch or
tag; `git grep` searches each one. The toolchain commit (`5dc5605`) did
not touch `.env`, yet it contains it, like every commit after the
weekend until the file was removed. `git log -S` shows where a secret
entered and left; `git grep` over all commits shows everywhere it is.

**Common mistake.** Searching only the current branch. Use `--all`: a
secret on a branch nobody merged is still in the repository.

## Problem 2 — Settings

**How to think about it.** Deny rules go in a `deny` list next to
`allow`. Rules for files name the tool (`Read`) and a path relative to
the project with `./`. Rules for commands name `Bash` and the command,
with `*` as a wildcard.

**Worked solution.** `exercises/27/homework/solutions/settings.json`:

```json
{
  "permissions": {
    "allow": [
      "Bash(go build *)",
      "Bash(go test *)",
      "Bash(go vet *)"
    ],
    "deny": [
      "Read(./.env)",
      "Read(./.env.*)",
      "Bash(git push *)",
      "Bash(git push)"
    ]
  }
}
```

Check it:

```bash
python3 -m json.tool .claude/settings.json > /dev/null && echo valid
```

    valid

`Bash(git push *)` matches `git push origin main`; the plain
`Bash(git push)` matches the command with no arguments. Then open
`/permissions` in a session to see that the rules were loaded.

The `.env.*` rule also blocks reading `.env.example`. That file holds no
secrets, so you may prefer to allow it explicitly; deny rules win over
allow rules, so you would have to narrow the deny rule instead (for
example `Read(./.env.local)` and `Read(./.env.production)`).

## Problem 3 — The next toolchain

**How to think about it.** The steps are the same as in the chapter.
What makes the move safe is running the same checks before and after.

**Worked solution.**

1. Find out: `govulncheck ./...` (in CI, on every push and once a week)
   reports vulnerabilities with a "Fixed in" version. The Go release
   history page lists every patch release.
2. Before: note the `govulncheck` summary and run `go test -race ./...`.
3. Move: `go get toolchain@go1.26.N` with the new version.
4. After: `go version` shows the new version; `govulncheck ./...` no
   longer lists the vulnerabilities fixed in it; `go test -race ./...`
   passes; build and start the app once (`/healthz` answers `ok`).
5. Commit `go.mod` alone, with the reason:
   `Build with Go 1.26.N (fixes GO-2026-XXXX)`.

The command that shows the move fixed something is `govulncheck`, run
before and after. Without the "before", you only know there is nothing
left, not that the update was the reason.

## Challenge — Where else

**Worked solution.** After the rewrite and a forced push, the old key can
still be in:

- every clone made before the rewrite: colleagues' laptops, servers that
  deploy with `git pull`, CI runners with a cached checkout;
- forks of the repository;
- the hosting service: old pull request references, cached commit views,
  until they are cleaned up;
- the running server's environment and its `.env` file;
- backups of any of these machines;
- logs: the export key travelled in the URL, so every access log and
  proxy log that recorded `/export?key=...`;
- terminal scrollback and shell history of whoever ran `curl` with it;
- conversation history, if it was ever pasted into a prompt or printed
  by a command during a session;
- browser history, if someone opened the export URL.

The list is why rotating comes first. None of these places can be
cleaned with certainty; a rotated key makes all of them harmless.
