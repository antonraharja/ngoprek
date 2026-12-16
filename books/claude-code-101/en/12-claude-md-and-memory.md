# 12. CLAUDE.md and memory

Every session starts empty. Claude does not remember yesterday's
conversation, the command you use to run the tests, or that you told it
three times not to add default values. What it does get at the start of
every session is the content of its memory files. The main one is
`CLAUDE.md`.

## What CLAUDE.md is

`CLAUDE.md` is a Markdown file that Claude Code reads at the start of a
session and adds to the context. It is plain instructions, written by
you (or by Claude, with your review), for anyone working in the
project:

- how to build, test and run it,
- how the code is organised,
- the conventions and rules,
- what not to do.

It is the same information a good `README` gives a new colleague, aimed
at someone who will make changes today.

## Where the files are

There are several levels. All that apply are loaded together; a lower
level does not replace a higher one, it adds to it.

| File | Applies to | Shared? |
|---|---|---|
| `~/.claude/CLAUDE.md` | All your projects | No, it is in your home directory |
| `./CLAUDE.md` or `./.claude/CLAUDE.md` | This project | Yes, committed to git |
| `./CLAUDE.local.md` | This project, you only | No: add it to `.gitignore` |
| `sub/dir/CLAUDE.md` | Files under `sub/dir/` | Yes |

Files in the directory where you start Claude and in the directories
above it are loaded at launch. A `CLAUDE.md` in a subdirectory is loaded
later, when Claude reads or edits a file in that subdirectory. A large
repository can use this to keep instructions next to the code they are
about: `web/CLAUDE.md` for frontend rules, `db/CLAUDE.md` for migration
rules.

The user-level file is for your personal rules, the ones you want in
every project: your preferred language for comments, "do not commit
unless I ask", "no emoji in log messages". The project file is for rules
of the project, which everybody working on it should follow.

If a repository has an `AGENTS.md` file and no `CLAUDE.md`, Claude Code
reads `AGENTS.md`. Some other coding tools use that name.

## /init

In a project with code but no `CLAUDE.md`, run:

```text
/init
```

Claude reads the repository (build files, the directory layout, the
README, existing configuration) and writes a starting `CLAUDE.md`. Treat
it as a draft. It describes what is there; it does not know your rules
until you write them. Read it, delete what is obvious from the code,
and add the decisions that are not.

## What to put in

The test for each line: *would Claude do the wrong thing without it?*
If not, the line costs context and adds nothing.

Good content:

- **Commands.** The exact build, test, lint and run commands, including
  flags. `go test -race ./...` rather than "run the tests".
- **Rules that are not visible in the code.** Things you decided and the
  code does not show:
  - "Configuration values have no defaults. If a value is not given,
    ask; do not invent one."
  - "Load everything locally. No CDN links for CSS, fonts or scripts."
  - "Log security events (logins, failed logins, permission denials)
    with `log/slog`, event name in the `event` attribute."
  - "Standard library only, plus `modernc.org/sqlite`. Ask before adding
    a dependency."
- **Layout** in a few lines, when it is not obvious from the file names.
- **Pitfalls.** "Templates are embedded: restart the server after
  editing them." "Tests use `:memory:` databases; do not write files in
  tests."
- **Workflow.** "Do not commit unless asked." "One feature per commit."
  "Run `go vet ./...` before saying a task is done."

Content that does not belong:

- Things Claude can read from the code in a second: "We use Go." "The
  handlers are in `handlers.go`."
- Long explanations of how a library works.
- Secrets. `CLAUDE.md` is committed and sent to the model. Passwords,
  tokens and keys do not go here.
- Rules nobody follows. If the code does something else, Claude sees
  both and has to guess which one is right.
- Content that changes every day, such as the current task. That goes in
  the prompt, or in a handoff note ([Chapter 13](13-the-context-window.html)).

Keep the project file short. The documentation suggests under 200 lines
per file. A long file costs context in every session and makes each
rule weigh less.

`exercises/12/CLAUDE.md` is the file Snipbox uses from Part 4 onwards.
Read it now; it is about forty lines.

::: try-this
Open a project of your own and write the three rules you have had to
repeat most often to a new colleague. Would Claude know them from the
code alone?
:::

## Imports

A `CLAUDE.md` can include another file with `@` and a path:

```markdown
See @spec.md for what the app does.

## Commands
...
```

The path is relative to the file that contains the import. Imported
files can import others, up to four levels deep. An `@path` inside a
code span or a fenced code block is not expanded, so you can still
write about paths in examples. On Windows, write paths with forward
slashes.

Use imports to point at documents that already exist (a spec, a style
guide) instead of copying them. Be careful with size: an imported file
is loaded in full, every session.

## Rules for parts of the code

For rules that apply only to some files, use `.claude/rules/`. Each
Markdown file there is a set of rules. A file with a `paths:` list in
its front matter is loaded only when Claude works with matching files:

```markdown
---
paths:
  - "templates/**/*.html"
---

# Templates

- Use html/template escaping. Never convert user input to template.HTML.
- No inline <script> or style attributes: the Content-Security-Policy
  allows only files from /static/.
- No CDN links. CSS and images go in static/.
```

This file is `exercises/12/dot-claude/rules/templates.md`; in a project
it goes in `.claude/rules/templates.md`. Rules without `paths:` are
loaded for every session, like `CLAUDE.md`. Personal rules for all
projects go in `~/.claude/rules/`.

## Personal project notes: CLAUDE.local.md

`CLAUDE.local.md` sits next to `CLAUDE.md` and is for notes about this
project that only you need: the address of your test server, the fact
that you use a different port because something else runs on 4000.
Add it to `.gitignore`. It is loaded like `CLAUDE.md`.

## Auto memory

Besides the files you write, Claude Code can keep its own notes: things
it learned while working with you, such as a correction you gave twice.
This is **auto memory**. The notes are stored per project, under
`~/.claude/projects/<project>/memory/`, with an index file `MEMORY.md`.
The start of the index (the first 200 lines or 25 KB) is loaded at the
beginning of each session.

Auto memory is in your home directory, not in the repository, so it is
not shared with your team. Treat it as a convenience: if a rule matters
to the project, put it in `CLAUDE.md`, where everyone sees it and it is
reviewed like code.

You can turn auto memory off with `/memory`, with the setting
`"autoMemoryEnabled": false`, or with the environment variable
`CLAUDE_CODE_DISABLE_AUTO_MEMORY=1`.

## /memory and what was loaded

`/memory` lists the memory files of the session and opens one in your
editor. It also has the switch for auto memory.

To see which files were actually loaded, and how much of the context
they use, run:

```text
/context all
```

The output has a section for memory files. If your rule is not working,
check here first that the file was loaded at all. A `CLAUDE.md` in a
subdirectory, for example, does not appear until Claude has read a file
in that directory.

## Asking Claude to update CLAUDE.md

When you correct Claude and the correction applies beyond the current
task, ask for it to be written down:

```text
Add a rule to CLAUDE.md: tests must not write files outside t.TempDir().
Keep the file's existing structure. Show me the diff.
```

Review that diff like any other. Claude tends to write rules longer
than they need to be.

## Context, not enforcement

`CLAUDE.md` is text in the context. Claude follows it most of the time.
It is not a guarantee: in a long session, with many other instructions,
a rule can be missed, or two rules can conflict and Claude picks one.

For anything that must *always* happen or *never* happen, use a
mechanism that does not depend on the model reading a sentence:

- A **permission rule** that denies the action
  ([Chapter 14](14-permissions-and-settings.html)). "Never read `.env`" is
  a deny rule, not a line in `CLAUDE.md`.
- A **hook**, a script that Claude Code runs before or after a tool, and
  that can block the action ([Chapter 33](33-extending-claude-code.html)).
- A **check in CI** that fails the build ([Chapter 32](32-claude-on-github.html)).

`CLAUDE.md` says what you want and why. The other three make sure.

## More on this chapter

One page goes deeper, with more examples and homework:

- [12a Growing a CLAUDE.md](12a-growing-claude-md.html)

## Homework

::: homework
### Problem 1 — Trim

`exercises/12/homework/01-bloated-claude.md` is a 70-line `CLAUDE.md`
for Snipbox. Cut it to the lines that would change what Claude does.
Aim for under 30 lines.

### Problem 2 — Which level?

`exercises/12/homework/02-which-level.txt` lists ten instructions. For
each, say where it belongs: `~/.claude/CLAUDE.md`, the project
`CLAUDE.md`, `CLAUDE.local.md`, a path-scoped rule in `.claude/rules/`,
a permission rule, or nowhere.

### Problem 3 — A rule for tests

Write a path-scoped rule file for Snipbox's `*_test.go` files with three
rules for tests. Use `paths:` front matter.

### Challenge — Check what is loaded

In a project with a `CLAUDE.md` in the root and another in a
subdirectory, start a session, run `/context all`, ask Claude to read a
file in the subdirectory, and run `/context all` again. What changed?
:::

Stuck or finished? Open the
[homework solutions page](12-claude-md-and-memory-solutions.html).
