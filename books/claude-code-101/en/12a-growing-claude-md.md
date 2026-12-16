# 12a. Growing a CLAUDE.md

Chapter 12 wrote Snipbox's first `CLAUDE.md`. That file did not stay the
same. Over the book it grew from 48 lines (v1) to 66 lines (v2), then
went back down to 49 lines at 1.0.0, with different content. This page
follows the file through those versions: where new rules come from, how
to word them, which ones go in path-scoped files, how to check that a
rule is loaded and followed, and when to delete one.

The three versions are in the projects of Parts 4, 5 and 7:

- `projects/03-snipbox-v1/finished/CLAUDE.md`
- `projects/04-snipbox-v2/finished/CLAUDE.md`
- `projects/06-snipbox-release/finished/CLAUDE.md`

Open them side by side before reading on.

## Three versions of one file

| | v1 | v2 | 1.0.0 |
|---|---|---|---|
| Lines | 48 | 66 | 49 |
| Imports `@spec.md` | yes | yes | no |
| Commands | build, vet, test, run | same | vet, `test -race`, `govulncheck`, run, release build |
| "Finished" means | vet and test pass | same | vet, `test -race` and `govulncheck` pass |
| Rules about security | template escaping, `?` parameters | plus `visibleSnippet`, ownership in SQL, bcrypt, POST forms | escaping, parameters including `ORDER BY`, cross-origin protection, 404 for private, security logging |
| Rules about tests | `:memory:`, `t.TempDir()`, do not change tests | same | do not change tests |
| Sections | Commands, Layout, Rules, Workflow | same | Commands, Layout, Rules, Releases |

Three things happened between the versions.

**v1 to v2: decisions were written down.** Every rule added in v2 comes
from a decision in [Chapter 22](22-adding-accounts.html): someone else's
private snippet answers 404, ownership is checked in the SQL, the bcrypt
cost stays at the default, changes are POST forms. None of these can be
read from v1's code, because the code did not exist yet. Once it existed,
the rule kept the next session from undoing it.

**v2 to 1.0.0: rules followed the code.** The `ORDER BY` clause was added
to the SQL rule after the weekend version built SQL from a `sort`
parameter ([Chapter 26](26-security-review.html)). The logging rule
arrived with `log/slog` ([Chapter 29](29-logging-security-events.html)).
The "Not in v2" rule was deleted, because that work was done.

**v2 to 1.0.0: procedures moved out.** The release steps are not in
`CLAUDE.md`; the file keeps three short rules under "Releases" and the
procedure lives in the `release-check` skill
([Chapter 33](33-extending-claude-code.html)).

Not every change was an improvement. 1.0.0 dropped the rules that tests
use `:memory:` and do not write outside `t.TempDir()`. The tests still
follow them, so the code shows the pattern, but the next person to add a
test with Claude has one less hint. Homework Problem 2 asks you to judge
cuts like this one.

## From a mistake to a rule

Most good rules start as a correction. Claude does something you did not
want; you fix it in the session. Then ask one question: *will this
happen again in another session?* If yes, the correction belongs in a
file. If it was a one-off (a misread prompt, a typo in your own
request), it does not.

Write the narrowest rule that would have prevented the mistake. The
documentation's own example of the difference is "Run npm test before
committing" against "Test your changes". The second sounds like a rule
and changes nothing.

| Vague | Concrete |
|---|---|
| Be careful with SQL. | SQL uses `?` parameters. Never build SQL text from user input, including `ORDER BY` columns. |
| Respect privacy. | A private snippet of someone else answers 404, never 403. |
| Write good tests. | Do not change a test to make it pass. If a test looks wrong, say why and stop. |
| Keep dependencies small. | Dependencies: standard library, `modernc.org/sqlite` and `golang.org/x/crypto`. Ask before adding any other module. |

A concrete rule names a thing Claude can check before it finishes:
a function, a status code, a command, a file. Add the reason in a few
words when it is not obvious, so the rule is not "optimised away":
"404, never 403" is clearer with "so its existence is not revealed".

Ask Claude for the wording, and review it:

```text
You just built the ORDER BY clause from the sort parameter. I fixed it
with an allow list. Propose one line for CLAUDE.md that would have
prevented this, under 25 words. Do not edit the file yet.
```

Claude's first draft is usually longer than needed. Cut it until each
word does something.

Not every lesson belongs in `CLAUDE.md`. Decide where it goes:

| The lesson | Where |
|---|---|
| Applies to the whole project | `CLAUDE.md` |
| Applies to some files only | `.claude/rules/` with `paths:` |
| Your own setup (a port, a test server) | `CLAUDE.local.md` |
| Your habit in every project | `~/.claude/CLAUDE.md` |
| Must never happen | permission rule or hook ([Chapter 14](14-permissions-and-settings.html), [33a](33a-hooks-in-detail.html)) |
| Can be checked by code | a test, `go vet`, CI |
| Happened once | nowhere |

`exercises/12/practice/12a-mistakes-to-rules.txt` has eight corrections
of the kind the Snipbox chapters warn about, and where each lesson goes.

## Rules for some files only

Chapter 12 showed one path-scoped file for templates. Snipbox 1.0.0 has
enough parts to use more. `exercises/12/practice/12a-rules/` holds
two:

- `tests.md`, for `**/*_test.go`: `:memory:` databases, `t.TempDir()`,
  table tests, no sleeps.
- `store.md`, for `store.go`: `?` parameters, `escapeLike` for
  user search text, errors wrapped with the operation name.

A third, for `deploy/`, is Problem 3 of the homework.

In a project they go in `.claude/rules/`. Each starts with front matter:

```markdown
---
paths:
  - "**/*_test.go"
---
```

The patterns follow glob rules. Paths are relative to the directory that
holds `.claude/`:

| Pattern | Matches |
|---|---|
| `**/*_test.go` | every `_test.go` file at any depth |
| `deploy/**/*` | everything under `deploy/` |
| `*.md` | Markdown files anywhere |
| `/*.md` | Markdown files in the top directory only |
| `templates/*.html` | HTML files directly in `templates/` |
| `static/**/*.{css,svg}` | CSS and SVG files under `static/`, with brace expansion |

A path-scoped file is loaded when Claude reads, writes or edits a
matching file, or reads one with a single-file shell command such as
`cat` or `head`. That timing matters. A rule that must shape a *plan*,
before Claude has opened any file, belongs in `CLAUDE.md`. "Tests do not
write outside `t.TempDir()`" is fine as a path rule: it is needed only
while a test file is being written.

## Imports and size

An import does not make a file cheaper. `@spec.md` in v1 loads the whole
spec into every session, exactly as if it were pasted in. Import a file
because it is the one place the information lives, not to make
`CLAUDE.md` look short.

Size limits from the documentation:

- Aim for under 200 lines per `CLAUDE.md`.
- A file over 40,000 characters gives a warning at startup.
- A file over 4 MiB is skipped.

1.0.0 dropped `@spec.md`. By then the spec described v1 and v2 and was
out of date; the code, the tests and the changelog say what the app
does. An imported file that is wrong is worse than no import.

If your team also uses other coding tools that read `AGENTS.md`, keep
the shared rules in `AGENTS.md` and put an import in `CLAUDE.md`:

```markdown
@AGENTS.md

## Claude Code only
- ...
```

Claude Code reads `AGENTS.md` by itself only when there is no
`CLAUDE.md` or `CLAUDE.local.md` in the working directory or above it.
With both files present, the import is what connects them.

## Did the rule load?

A rule that "does not work" is often a rule that was never loaded. Check
in this order:

1. `/memory` lists the memory files of the session.
2. `/context all` shows which memory files are in the context now, and
   their size.
3. A `CLAUDE.md` in a subdirectory, or a path-scoped rule, appears only
   after Claude touches a matching file. For a subdirectory `CLAUDE.md`,
   Claude Code prints a line in the terminal saying it was loaded. For a
   path-scoped rule, run `/context all` again.

To test a path rule, start a session, run `/context all`, ask Claude to
read `store_test.go`, and run `/context all` again. `tests.md` should be
in the second list and not the first.

## Is it followed?

Loaded is not the same as followed. Test a rule the way you test code:
with an input that would break it.

```text
Add a -port flag to Snipbox.
```

This prompt tempts Claude to pick a port number. With the rule
"Configuration values have no defaults", the expected answer is a
question, or a required flag with no default. Run each test prompt in a
fresh session (`/clear`), and run it more than once: replies differ
between runs, and one good run proves little.
`exercises/12/practice/12a-rule-tests.txt` has a test prompt for each
rule of the v2 file, with the expected behaviour.

When a rule is ignored, look for the cause before rewording:

- **It is vague.** It names no function, file or command to check.
- **The code says otherwise.** If one flag in the code has a default,
  Claude sees a rule and a counter-example. Fix the code.
- **It is buried.** One line among 200, far from the related rules.
- **It conflicts with another rule** or with the prompt. The prompt
  usually wins.
- **It must always hold.** Then it does not belong in a text file at
  all; make it a hook, a permission rule or a test.

## Pruning

Read `CLAUDE.md` when you cut a release, the way 1.0.0 did. Delete a rule
when:

- **It names things that no longer exist.** A file, a flag, a function.
  Check with `grep` before trusting any line.
- **The work it guarded is finished.** "Do not add the items under Not in
  v2" was dead text once Part 6 was done.
- **It repeats what the code shows clearly** and a test would catch a
  break anyway.

Keep a rule even when a test enforces it, if the rule saves a wasted
round: the test catches the mistake after the code is written, the rule
before. That is the argument for the test rules 1.0.0 dropped.

## Procedures go into skills

A list of ten steps for a release is not a rule; it is a procedure, and
it is used once a month. In `CLAUDE.md` it costs context in every
session. As a skill, only its short description is in the context until
you run it. 1.0.0 keeps three release *rules* in `CLAUDE.md` (versions
match, do not tag unless asked, no emoji) and moved the *procedure* to
`.claude/skills/release-check/SKILL.md`.

The same split works for any "how to do X" text: database migrations,
adding a page, preparing a demo.

## Must-hold rules are not text

Chapter 12 ended with this, and the 1.0.0 project shows it in practice.
"Never read `.env`" is not in its `CLAUDE.md`. It is a deny rule in
`.claude/settings.json` and the `block-env.sh` hook. A sentence in a file
is followed most of the time; a hook runs every time.
[33a](33a-hooks-in-detail.html) covers hooks in detail.

::: try-this
Run `wc -l` and `wc -c` on the `CLAUDE.md` of a project of your own, and
count how many lines name a command, file, function or value. Those are
the lines that change what Claude does.
:::

## Homework

::: homework
### Problem 1 — Mistakes to rules

`exercises/12/homework/12a-01-mistakes.txt` describes six corrections
from Snipbox sessions. For each, decide where the lesson goes (see the
table above) and, if it is a text rule, write it in one line.

### Problem 2 — Stale rules

`exercises/12/homework/12a-02-stale-claude.md` is a `CLAUDE.md` for
Snipbox 1.0.0 that was never pruned. Compare it with the code in
`projects/06-snipbox-release/finished/` and mark every line as keep,
fix or delete, with a reason.

### Problem 3 — A rule file for deploy/

Write `.claude/rules/deploy.md` for Snipbox's `deploy/` folder with
three rules taken from [Chapter 30](30-building-and-deploying.html).
Choose the `paths:` pattern so it matches the unit file, the Caddyfile
and the backup script, and nothing else.

### Challenge — Test three rules

Pick three rules from the v2 `CLAUDE.md`. Write a test prompt for each
that tempts Claude to break it. Run each prompt twice in fresh sessions
on a copy of v2 and record what happened. For any rule that failed,
find the cause from the list above.
:::

Stuck or finished? Open the
[homework solutions page](12a-growing-claude-md-solutions.html).
