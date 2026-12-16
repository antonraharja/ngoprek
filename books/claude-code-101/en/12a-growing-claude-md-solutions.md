# 12a. Growing a CLAUDE.md — Homework solutions

The solution files are in `exercises/12/homework/solutions/`.

## Problem 1 — Mistakes to rules

**How to think about it.** Ask two questions for each correction. Will
it happen again in another session? If not, it goes nowhere. If yes,
must it hold *every* time? Then text is not enough: use a permission
rule, a hook or a test. Only what remains is a text rule, and then the
question is who it applies to: everyone, some files, or only you.

**Worked solution.** `exercises/12/homework/solutions/12a-01-mistakes.txt`:

| # | Where | Why |
|---|---|---|
| 1 | `CLAUDE.local.md` | The port is your machine's problem. In `CLAUDE.md` it would push your colleagues to 4100 |
| 2 | `CLAUDE.md` | A project rule about scope. Check first: v1 and v2 already say not to add "Later" features; the new line generalises it |
| 3 | `.claude/rules/tests.md` | Only needed while writing tests, so a path-scoped rule |
| 4 | Permission rule | A force push must never happen; a deny rule for `Bash(git push --force *)` holds every time, a sentence does not |
| 5 | `~/.claude/CLAUDE.md` | Your habit in every project. Snipbox's `CLAUDE.md` also has it, because the team agreed |
| 6 | `CLAUDE.md` and a check | The rule prevents most cases; a secret scanner in CI catches the rest |

**Common mistakes.**

- Putting the port in `CLAUDE.md`. It works for you and breaks for
  everyone else.
- Writing "never force push" in `CLAUDE.md` and stopping there. That is
  a wish. The deny rule is the guarantee; the text line can stay as the
  reason.
- Writing rules for one-off events. A misread prompt is fixed by a
  better prompt, not by a new line read in every future session.

## Problem 2 — Stale rules

**How to think about it.** Check every name in the file against the
code: does the file, flag, function or constant exist? Then check every
rule against the definition of a useful rule: does it name something
Claude can check? Then remove anything that belongs in a prompt.

`grep` does the first part quickly:

```bash
cd projects/06-snipbox-release/finished
grep -c debug main.go          # 0: there is no -debug flag
ls extras.go                   # No such file or directory
grep -n "func (a \*app) visibleSnippet" handlers.go
```

**Worked solution.** `exercises/12/homework/solutions/12a-02-pruned-claude.md`:

| Line | Decision | Reason |
|---|---|---|
| `@spec.md` | Delete | The spec describes v1 and v2; 1.0.0 stopped importing it |
| Commands | Fix | 1.0.0 is finished when `go test -race` and `govulncheck` pass |
| `-debug` run line | Delete | There is no `-debug` flag |
| Layout with `extras.go` | Fix | `extras.go` was removed in v3; `middleware.go` and `deploy/` are missing |
| No defaults | Keep | Add "do not invent one": the short form leaves room |
| "Write clean, secure, well-tested code" | Delete | Names nothing Claude can check |
| `template.HTML` | Keep | |
| SQL `?` parameters | Fix | Add "including `ORDER BY` columns", the lesson of Part 6 |
| `exportKey` constant | Delete | The export endpoint and its key are gone; the line also pointed at a secret in the code |
| `visibleSnippet` | Keep | The function exists; the solution adds the 404 rule to it |
| `log.Printf` | Fix | 1.0.0 logs with `log/slog`; the rule names the security events |
| "Not in v2" | Delete | That work is done |
| Do not change a test | Keep | Add "say why and stop" so Claude knows what to do instead |
| Current task | Delete | It belongs in the prompt |
| No commits, no emoji | Keep | |

**Common mistakes.**

- Trusting the layout section. It is the part that goes stale first,
  because files are added and removed without anyone opening
  `CLAUDE.md`.
- Keeping the `exportKey` line "for reference". A rule that names
  removed code invites Claude to put it back.

## Problem 3 — A rule file for deploy/

**How to think about it.** The pattern must match `deploy/snipbox.service`,
`deploy/Caddyfile` and `deploy/backup.sh`. `deploy/**` matches
everything under `deploy/`; `deploy/*.service` would miss the other two.
The rules come from decisions in Chapter 30 that the files themselves do
not enforce.

**Worked solution.** `exercises/12/homework/solutions/12a-03-deploy.md`:

```markdown
---
paths:
  - "deploy/**"
---

# Deployment files

- Paths and addresses in these files (/usr/local/bin, /var/lib/snipbox,
  /var/backups/snipbox, 127.0.0.1:4000, snipbox.example.com) are the
  book's example. Do not change them unless asked, and do not invent
  new ones.
- Snipbox runs behind Caddy with HTTPS, so the unit passes
  -secure-cookies. The app listens on 127.0.0.1 only.
- No secrets in unit files or the Caddyfile. Values that must stay
  private go in an EnvironmentFile readable only by root.
```

**Common mistakes.**

- A pattern like `**/deploy*`. It also matches a future `deploy_test.go`
  anywhere in the tree.
- Rules the files already show, such as "the unit file has
  `Restart=on-failure`". Claude reads that when it opens the file.

## Challenge — Test three rules

There is no single answer. A useful record has, for each rule: the test
prompt, what happened in each run, and, for a failure, the cause from
the list on the page.

Rules that are easy to test with v2: no defaults (ask for a `-port`
flag), no CDN (ask for a nicer look), `visibleSnippet` (ask for a
download endpoint). `exercises/12/practice/12a-rule-tests.txt` has these
and more. If a rule passed twice, that is evidence, not proof. If it
failed once, it is worth a look: a rule that fails one run in two is a
rule you cannot rely on.
