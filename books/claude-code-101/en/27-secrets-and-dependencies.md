# 27. Secrets and dependencies

Two findings of the weekend version are not bugs in the usual sense. The
code does what it was written to do. The problem is what the repository
holds: a key in the source code and a `.env` file with a webhook URL,
both committed. And one finding from Chapter 25 was not in Snipbox's code
at all: the Go version that built it had eighteen known vulnerabilities.

This chapter handles both kinds: secrets that leaked into Git, and code
that came from someone else.

## Find the secrets

Search the working tree first:

```bash
git grep -n "sk-fake"
```

    .env:2:SNIPBOX_WEBHOOK_URL=https://hooks.example.com/services/T0000/B0000/sk-fake-webhook-9d2f41c7
    .env:3:SNIPBOX_EXPORT_KEY=sk-fake-7c1e9a40b2d84f6e93a5c0d1
    extras.go:13:const exportKey = "sk-fake-7c1e9a40b2d84f6e93a5c0d1"

Real secrets do not share a prefix, so search for their shapes too:
`key`, `token`, `secret`, `password`, `Bearer`, long hex or base64
strings, URLs with credentials in them. Asking Claude helps here, because
it reads every file and recognises patterns:

```text
List every value in this repository, including its Git history, that
looks like a credential: API keys, tokens, passwords, webhook URLs with a
secret in the path, private keys. For each: the file, the commit that
added it, and whether it is still in the current tree. Do not print the
full value; show the first 8 characters.
```

The last line keeps the full secret out of the conversation and out of
your terminal's scrollback. The conversation is sent to the model; there
is no reason to send the secret again.

## Rotate first

A secret that was committed and pushed is leaked. You do not know who
cloned the repository, which CI job cached it, which laptop has a copy.
So the first step is not in Git at all:

1. **Rotate**: create a new webhook URL at the chat service and disable
   the old one; generate a new export key. The old values stop working.
2. **Remove** the secrets from the code and stop tracking the file.
3. **Optionally rewrite history**, so the old values are not in new
   clones. This is cleanup, not protection: step 1 is the protection.

People skip step 1 because step 3 feels like it undoes the mistake. It
does not.

## Stop tracking the file

```bash
git rm --cached .env
echo .env >> .gitignore
git add .gitignore
git commit -m "Stop tracking .env"
```

    rm '.env'

`--cached` removes the file from Git and leaves it on disk, where the
app on your machine still reads it. Add an `.env.example` with the
variable names and no values, so the next person knows what to set
(`exercises/27/dot-env-example`; rename it to `.env.example`):

    SNIPBOX_WEBHOOK_URL=

The secret is still in the history:

```bash
git log --oneline -S "sk-fake-webhook" --all
```

    9b32013 Stop tracking .env
    afffd87 Weekend: search highlight, sort, export, debug page, notifications, view counter

`-S` lists commits that add or remove the string. (Hashes in this chapter
come from a different run than Chapter 25's; yours differ again.) The weekend commit
added it, the new commit removed it, and anyone can read the old version:

```bash
git show afffd87:.env
```

    # Local settings for the weekend features. Rename to .env for local use.
    SNIPBOX_WEBHOOK_URL=https://hooks.example.com/services/T0000/B0000/sk-fake-webhook-9d2f41c7
    SNIPBOX_EXPORT_KEY=sk-fake-7c1e9a40b2d84f6e93a5c0d1

## Rewrite the history

`git filter-repo` rewrites every commit in a repository. It is a separate
tool (`pip install git-filter-repo`, or your package manager), and it
refuses to run in a repository that is not a fresh clone, so you cannot
break your working copy by accident. Work on a mirror clone:

```bash
git clone --mirror --no-local ~/snipbox-audit ~/snipbox-clean.git
cd ~/snipbox-clean.git
```

A file `replacements.txt` (`exercises/27/replacements.txt`) lists the literal strings, or `regex:` patterns,
to replace in every file of every commit:

    sk-fake-7c1e9a40b2d84f6e93a5c0d1==>REMOVED
    regex:sk-fake-webhook-[0-9a-f]+==>REMOVED

Remove `.env` from all commits and replace the key where it appears in
code:

```bash
git filter-repo --invert-paths --path .env --replace-text ../replacements.txt
```

The end of the output:

    NOTICE: Removing 'origin' remote; see 'Why is my origin removed?'
            in the manual if you want to push back there.
            (was /home/ana/snipbox-audit)
    Parsed 3 commits
    New history written in 0.02 seconds; now repacking/cleaning...
    Repacking your repo and cleaning out old unneeded objects
    Completely finished after 0.04 seconds.

Check:

```bash
git log --all --oneline -S sk-fake
git grep -n REMOVED weekend
```

The first command prints nothing. The second:

    weekend:extras.go:13:const exportKey = "REMOVED"

Every commit from the first changed one onwards has a new hash. Pushing
this history means `git push --force` to every branch, and everyone who
has a clone must clone again; a `git pull` would bring the old commits
back. A hosting service can keep old commits reachable for a while
through pull request references and caches; GitHub's documentation on
removing sensitive data from a repository describes the extra steps.
These steps were not run against GitHub for this book.

::: warn
Do not let an agent run `git filter-repo` or `git push --force` on its
own. Both are hard to undo. Run them yourself, on a mirror, after you
have read what they will do. Chapter 14's deny rules can block
`git push` in Claude Code entirely.
:::

## Configuration instead of constants

If the export feature stays, its key belongs in the environment, read
once at startup:

```go
exportKey := os.Getenv("SNIPBOX_EXPORT_KEY")
if exportKey == "" {
	// no key set: the export route is not registered at all
}
```

Three more changes make the check itself sound: the key travels in a
header (`Authorization: Bearer ...`), not in the URL, where it lands in
access logs and browser history; the comparison uses
`subtle.ConstantTimeCompare`, so the time it takes does not reveal how
many characters were right; and an empty variable means "feature off",
never a default key.

The finished version (v3) took the other road: it removed the export.
A backup of Snipbox is a copy of its database file (Chapter 30). A
feature that is not there needs no key.

## Keep secrets out of Claude's reach

Claude Code reads files to do its work. A `.env` in the project folder is
one `Read` away from the conversation. Deny it in the project settings
(Chapter 14), in `.claude/settings.json`:

```json
{
  "permissions": {
    "deny": [
      "Read(./.env)",
      "Read(./.env.*)"
    ]
  }
}
```

Deny rules win over allow rules from any settings file. `/permissions`
shows which rules are active. A deny rule for the `Read` tool is not a
sandbox, though: it governs that tool. The stronger arrangement is to keep
production secrets out of the project folder altogether, on the server,
and to use only made-up values on your machine.

Never paste a secret into a prompt. If Claude needs to know that a
variable exists, give it the name.

## Dependencies

Every module in `go.mod` is code you run and did not write. So is the Go
toolchain.

### Known vulnerabilities

Chapter 25 ended with `govulncheck` reporting:

    Your code is affected by 18 vulnerabilities from the Go standard library.

All eighteen were fixed in Go 1.26.12 or earlier. The `toolchain` line in
`go.mod` tells the `go` command which version to build with; if it is
newer than the installed one, `go` downloads it:

```bash
go get toolchain@go1.26.12
```

    go: added toolchain go1.26.12

```bash
git diff go.mod
```

    @@ -2,6 +2,8 @@ module example.com/snipbox
     
     go 1.26.0
     
    +toolchain go1.26.12
    +
     require (
     	golang.org/x/crypto v0.62.0
     	modernc.org/sqlite v1.64.0

```bash
go version
govulncheck ./...
```

    go version go1.26.12 linux/amd64
    No vulnerabilities found.

Then the tests, with the new toolchain:

```bash
go test ./...
```

    ok  	example.com/snipbox	0.252s

(`go test -race` still fails on the view counter; that is Chapter 28.)
Commit the change on its own, with the reason in the message.

### Outdated modules

`go list -m -u` shows available updates. For the modules you require
directly:

```bash
go list -m -u -f '{{if not .Indirect}}{{.Path}} {{.Version}}{{if .Update}} [{{.Update.Version}}]{{end}}{{end}}' all
```

    example.com/snipbox 
    golang.org/x/crypto v0.62.0
    modernc.org/sqlite v1.64.0

No version in brackets: both are current. `go list -m -u all` without the
filter prints 30 lines, one per module in the build, most of them
dependencies of `modernc.org/sqlite`.

To update one module: `go get modernc.org/sqlite@latest`, then
`go mod tidy`, `go test -race ./...`, and a look at the module's release
notes for anything that changes behaviour. One module per commit, so a
broken update can be reverted alone.

### Dependencies that Claude adds

Ask Claude for a feature and it may add a module: a router, a validation
library, a UUID package. Each one brings its own dependencies, updates
and vulnerabilities. In every diff you review (Chapter 20), look at
`go.mod` first, and for each new line ask:

- Does the standard library already do this? (Snipbox's routing,
  templates, logging and cross-origin check are all standard library.)
- Who maintains it, and when was its last release?
- What is its license, and is that compatible with yours?
- How many modules does it pull in? Compare `go list -m all | wc -l`
  before and after.

A rule in `CLAUDE.md` makes this a question instead of a surprise:

    - Do not add a dependency without asking first. Name the module, the
      reason, and the standard library alternative.

## Summary

- A committed secret is leaked. Rotate it first, then remove it, then
  (optionally) rewrite history with `git filter-repo` on a mirror.
- `git rm --cached` stops tracking a file; the history still has it.
- Secrets come from the environment, never from a constant, and an empty
  value turns a feature off.
- Deny `Read` of `.env` files in project settings; better, keep real
  secrets out of the project folder.
- `govulncheck` covers the Go toolchain as well as modules. Update one
  thing per commit, and run the tests after each.
- Review every new line in `go.mod`.

## Homework

The files are in `exercises/27/homework/`.

::: homework
### Problem 1 — Everything in the history

In the audit repository, find every commit that contains a value starting
with `sk-fake`, in any file, on any branch. Give the commands, and explain
why `git grep sk-fake` alone is not enough.

### Problem 2 — Settings

Write a `.claude/settings.json` for Snipbox that denies reading `.env`
and `.env.*`, and denies `git push`. Check that it is valid JSON. Start
from `exercises/27/homework/settings-starter.json`.

### Problem 3 — The next toolchain

A new Go patch release comes out next month. Write the steps you take to
move Snipbox to it, from finding out that it exists to the commit. Which
commands show that the move fixed something?

### Challenge — Where else

After the history rewrite, list every place where the old export key may
still exist. Include places outside Git.
:::

Stuck or finished? Open the
[homework solutions page](27-secrets-and-dependencies-solutions.html).
