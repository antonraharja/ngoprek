# 12. CLAUDE.md and memory — Homework solutions

The solution files are in `exercises/12/homework/solutions/`.

## Problem 1 — Trim

**How to think about it.** Ask of each line: would Claude do the wrong
thing without it? Delete what it can read from the code, what is
general advice, and what changes every day. Move secrets out entirely.

**Worked solution.** `exercises/12/homework/solutions/01-trimmed-claude.md`
is 21 lines. What went, and why:

| Section | Decision |
|---|---|
| About this project | Deleted. Claude knows what Go is; the sentence about the project belongs in the README or spec |
| Technology | Deleted. `go.mod` and the imports say all of it |
| Files | Deleted. The file names say it. A layout section is worth keeping only when the names do not |
| How to work | Deleted. "Write clean code" and "be careful" do not change behaviour; they are not checkable |
| Commands | Kept, as a code block |
| Rules | Kept: each is a decision the code does not show |
| Current work | Deleted. It belongs in the prompt |
| Database password | Deleted, and the password must be changed: it was committed. See [Chapter 27](27-secrets-and-dependencies.html) |
| Misc | The restart note is kept as a rule. "Be concise" is a personal preference: it goes in `~/.claude/CLAUDE.md` |

**Common mistakes.**

- Keeping "Make sure the code is secure." It sounds important, but it
  gives Claude nothing specific to do. "SQL uses `?` parameters" does.
- Moving the password to `CLAUDE.local.md`. That file is not committed,
  but it is still sent to the model in every session. Secrets go in
  neither.

## Problem 2 — Which level?

**Worked solution.**

| # | Instruction | Where |
|---|---|---|
| 1 | Run the tests with `go test ./...` | Project `CLAUDE.md` |
| 2 | No long summaries | `~/.claude/CLAUDE.md` (personal preference) |
| 3 | Never read `.env` | A deny permission rule. A line in `CLAUDE.md` can be missed; a rule cannot |
| 4 | My server runs on 4100 | `CLAUDE.local.md` |
| 5 | Migrations must be reversible | `.claude/rules/` with `paths: ["db/migrations/**"]` |
| 6 | Snipbox uses Go | Nowhere: visible from the code |
| 7 | No dependencies without asking | Project `CLAUDE.md` |
| 8 | The production API key | Nowhere. Not in any file that is loaded into the context |
| 9 | No emoji in commit messages, every project | `~/.claude/CLAUDE.md` |
| 10 | Today: finish search | Nowhere: the prompt |

**Common mistakes.**

- Putting number 3 only in `CLAUDE.md`. It is reasonable to have it
  there *as well*, as an explanation, but the deny rule is what
  enforces it ([Chapter 14](14-permissions-and-settings.html)).

## Problem 3 — A rule for tests

**Worked solution.** `exercises/12/homework/solutions/03-tests-rule.md`:

```markdown
---
paths:
  - "**/*_test.go"
---

# Tests

- Use OpenStore(":memory:") for a database; never a file in the
  working directory. Files go in t.TempDir().
- Use table-driven tests with t.Run for cases of the same function.
- Handler tests go through the full router with net/http/httptest, so
  middleware is tested too.
```

In a project it goes in `.claude/rules/tests.md`. It is loaded only when
Claude works with a test file, so sessions about templates do not carry
it.

**Common mistakes.**

- A glob that does not match: `*_test.go` matches only files in the
  root directory; `**/*_test.go` matches in every directory.

## Challenge — Check what is loaded

The first `/context all` lists the root `CLAUDE.md` (and your user
`~/.claude/CLAUDE.md`, if you have one) under memory files. The
subdirectory file is not there. After Claude reads a file in the
subdirectory, the second `/context all` lists the subdirectory
`CLAUDE.md` too, and the memory files take a little more of the
context. This is why a rule that "does not work" is sometimes a rule
that was never loaded.
