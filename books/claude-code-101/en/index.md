# Claude Code 101

This book teaches software development with Claude Code, an AI coding agent
that reads a project, edits files and runs commands in a terminal. It is
written for developers who already know a programming language and have not
worked with an agent before.

The book follows one app from an empty folder to a release: Snipbox, a small
Go web app with a SQLite database for saving and sharing text snippets. You
write a spec, build the app with prompts, review and improve what Claude
writes, scan it for stability and security problems, have Claude fix them, and
release it through Git and GitHub.

"Vibe coding" usually means accepting whatever the model produces as long as
the app seems to run. This book uses the same tools with a different rule: you
stay responsible for every line. Each change is planned, read as a diff,
tested and committed, so a wrong turn can be undone and a problem can be traced
to the change that caused it.

## How the book is organised

The book has seven parts. Each part ends with a project that uses only what
the book has covered up to that point.

- **Part 1.** Getting ready: what an agent is, what you need, installing
  Claude Code, and how a session works. The project explores an existing
  repository and fixes a bug in it.
- **Part 2.** Git and GitHub: commits, diffs, branches, undoing changes,
  remote repositories and pull requests. The project creates the Snipbox
  repository.
- **Part 3.** Talking to Claude: writing prompts, plan mode, specs,
  `CLAUDE.md`, the context window, permissions and settings. The project
  writes the Snipbox spec and project rules.
- **Part 4.** Building the app: scaffolding, the first feature, running and
  debugging, tests, and working in small committed steps. The project is
  Snipbox v1.
- **Part 5.** Improving it: reviewing Claude's code, refactoring, adding user
  accounts, the interface and performance. The project is Snipbox v2.
- **Part 6.** Stability and security: a stability scan, a security review,
  secrets and dependencies, fixing findings with regression tests, and
  logging security events. The project audits a version of Snipbox with
  planted problems and fixes it.
- **Part 7.** Shipping: building and deploying, versions and releases,
  Claude on GitHub, and extending Claude Code with skills, subagents, hooks
  and MCP servers. The final project releases Snipbox 1.0.0.

## How each chapter is laid out

- An explanation of one topic, with the prompts and commands used.
- **Try this** boxes: short tasks to do right away.
- A **Homework** section at the end. Most chapters have a separate solutions
  page that explains the reasoning, then shows an answer.

Prompts, example files and every version of Snipbox are in the `exercises/`
and `projects/` folders of this book, and in one zip file linked from the book
page. Snipbox 1.0.0, the version the book ends with, is also published at
<https://github.com/antonraharja/snipbox>.

## What you need

- A computer with macOS, Linux or Windows, and a terminal.
- A Claude account with a plan that includes Claude Code, or a Claude Console
  account. [Chapter 02](02-what-you-need.html) lists the options.
- Git, Go 1.26 or newer, and a text editor.
- A GitHub account from Part 2 onwards.

Claude's replies in this book are shortened examples: the wording differs on
every run. Commands and settings were checked with Claude Code 2.1.348 in
December 2026; Claude Code changes often, so check `/help` and the official
documentation when something on screen does not match.

The first chapter explains what Claude Code is and how it differs from a chat
assistant.
