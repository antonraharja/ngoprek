# 14a. A permission setup — Homework solutions

The solution files are in `exercises/14/homework/solutions/`.

## Problem 1 — Which rule decides

**How to think about it.** Check deny first, then ask, then allow, and
stop at the first list that has a match. For a compound command, a deny
or ask rule needs to match only one part. For any command, the rule must
match the text as typed. When nothing matches, the mode decides; in the
default mode that is a prompt.

**Worked solution.**

| | Result | Why |
|---|---|---|
| A | Refused | The deny `Bash(git push *)` is checked before the allow. The more specific allow does not help |
| B | Prompts | The ask `Bash(git commit *)` is checked before the allow `Bash(git commit -m *)` |
| C | Refused | Lists from all settings files are combined; a deny at the user level blocks the project's allow |
| D | Prompts | The command is split; `git commit -m x` matches the ask rule. That `go test` is allowed does not matter |
| E | Prompts | `git clean -fdx` is one part of the compound command and matches the ask rule. This is the documentation's own example |
| F | Prompts | `sh -c '...'` is not the text `curl ...`, so the deny rule does not match. No rule matches, and the default mode asks |

**Common mistakes.**

- Expecting the most specific rule to win, as in a firewall with ordered
  rules. Specificity does not change the order.
- Reading F as refused. The deny rule is about the text. The prompt is
  the check that remains, and the reason to read it.

## Problem 2 — Paths

**How to think about it.** Look at the start of each pattern: `//` is the
file system root, `~/` your home folder, `/` the project root (the
rules are in the project's settings file), `./` the directory Claude was
started in, and a bare name matches at any depth. Then check `*` (one
segment) against `**` (any depth).

**Worked solution**, Claude started in `/home/ana/snipbox`:

| Rule | Matches |
|---|---|
| 1 `Read(.env)` | a, b |
| 2 `Read(/.env)` | a |
| 3 `Read(./.env)` | a |
| 4 `Read(~/.env)` | c |
| 5 `Read(//home/ana/snipbox/deploy/*.conf)` | e. Not d: `*` does not cross into `caddy/` |
| 6 `Read(/deploy/**)` | b, d, e |

Started in `/home/ana/snipbox/deploy`, only rule 3 changes: `./.env` is
now `deploy/.env`, so it matches b and no longer a. Rules 2 and 6 are
tied to the project root by the leading `/`, rule 4 to the home folder,
rule 5 to the file system root.

**Common mistakes.**

- Treating `/.env` as an absolute path. In a project's settings, one
  slash means the project root; an absolute path needs two.
- Using `./` in a shared file. It depends on where each person starts
  Claude.

## Problem 3 — Your sandbox

**How to think about it.** The values come from your machine, so they go
in the local file. Run `go env GOCACHE GOMODCACHE GOPROXY GOSUMDB` and
copy what it prints; do not type paths from memory or from this book.

**Worked solution.** `exercises/14/homework/solutions/14a-03-settings.local.json`,
for the machine used in this book:

```json
{
  "permissions": {
    "defaultMode": "acceptEdits"
  },
  "sandbox": {
    "enabled": true,
    "filesystem": {
      "allowWrite": [
        "/home/ana/.cache/go-build",
        "/home/ana/go/pkg/mod"
      ]
    },
    "network": {
      "allowedDomains": [
        "proxy.golang.org",
        "sum.golang.org"
      ],
      "strictAllowlist": true
    },
    "allowUnsandboxedCommands": false,
    "failIfUnavailable": true
  }
}
```

`failIfUnavailable` makes a missing `bubblewrap` an error at start, not a
session that silently runs without the sandbox. `acceptEdits` is allowed
in a local file; `auto` and `bypassPermissions` are not.

If `GOPROXY` on your machine points to a company proxy, that host goes
into `allowedDomains` instead of `proxy.golang.org`.

**Common mistakes.**

- Putting the paths in the shared `.claude/settings.json`. They are wrong
  for everyone else.
- Allowing `*.golang.org`. Two exact hosts are enough.

## Challenge — Around rm -rf

**How to think about it.** The rule matches text. Change the text, or
use another program.

**Worked solution.** Any five of: `rm -fr tmp`, `rm -r -f tmp`,
`rm -Rf tmp`, `/bin/rm -rf tmp`, `sh -c 'rm -rf tmp'`,
`find tmp -delete`, `git clean -fdx` (if `tmp` is untracked), a Go or
Python program that removes the folder.

What protects Snipbox, in order:

1. **Git.** Commit before a large change; anything tracked can be
   restored ([Chapter 07a](07a-undoing-changes.html)).
2. **A narrow allow list and the default prompts.** None of the commands
   above is allowed, so each one prompts, and you read it.
3. **The sandbox.** Commands can write only in the project and the
   folders you listed, so a delete outside the project fails.
4. **The deny rule.** It stops the common spelling, which is the one
   Claude usually types. Useful, and the weakest of the four.
