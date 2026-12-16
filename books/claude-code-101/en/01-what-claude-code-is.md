# 01. What Claude Code is

Claude Code is a program that runs Claude, Anthropic's language model,
as a coding agent on your own computer. You describe a task in plain
language. Claude reads your files, runs commands in your terminal, edits
code, runs the tests, and reports back. You approve, correct, or undo
what it did.

This chapter explains what that means in practice, how it differs from
asking a chatbot for code, and what way of working this book teaches.
There is nothing to install yet; that is Chapter 3.

## A chat assistant and an agent

Most developers have already pasted code into a chat window and asked
for help. That is a **chat assistant**: it sees only what you paste. It
answers with text. You copy the answer back into your editor, run it,
and paste the error message back into the chat if it fails. You are the
one who moves information between the model and your project.

An **agent** removes that copying. Claude Code is given **tools**: it
can list and read files, search the code, edit files, and run shell
commands such as `go test` or `git diff`. When you ask it to fix a
failing test, it does not guess from a pasted fragment. It runs the
test, reads the output, opens the files the output names, changes them,
and runs the test again.

| | Chat assistant | Claude Code |
|---|---|---|
| Sees | What you paste | The files in the folder you start it in, and what its commands print |
| Changes files | No, you copy the answer | Yes, after your permission |
| Runs commands | No | Yes, after your permission |
| Checks its own work | Only if you paste the result | Runs the build or tests itself |
| Where it runs | A browser tab | Your terminal, an editor, a desktop app, the web |

The model is the same kind of model in both cases. The difference is
what it is allowed to look at and do.

## The loop

Every task in Claude Code follows the same loop:

1. **Read.** Claude gathers context: it lists folders, opens files,
   searches for names, reads `CLAUDE.md` (Chapter 12).
2. **Plan.** It decides what to change. For a small task this is a
   sentence; for a large task you can ask for a written plan first
   (Chapter 11).
3. **Act.** It uses tools: edits files, runs commands. Each action that
   changes something asks for your permission, unless you have allowed
   it in advance (Chapter 14).
4. **Check.** It runs the build, the tests, or the program, and reads
   the result. If something fails, it goes back to step 1 with the new
   information.

The loop ends when Claude thinks the task is done, or when you stop it.
You see each step as it happens: which file it read, which command it
ran, what the command printed, which lines it changed.

```flowchart
N ask oval 0 0 You describe|the task
N read action 1 0 Read files|and output
N plan action 2 0 Decide what|to change
N act action 3 0 Edit files,|run commands
N check decision 4 0 Build and|tests pass?
N done oval 5 0 Report to you
E ask read
E read plan
E plan act
E act check
E check done label=yes
E check read label=no route=back
```

The **check** step is what makes an agent useful for real work. A model
that writes code without running it is often wrong in small ways: a
wrong import, a function that does not exist in this version of a
library, an off-by-one error. An agent that runs `go build` notices the
first two by itself. Whether it notices the third depends on whether
there is a test for it. That is one reason this book spends a whole
chapter on tests (Chapter 18).

::: try-this
Think of the last bug you fixed at work. Write down the steps you took
as the four steps of the loop: what you read, what you decided, what you
changed, how you checked. Which of those steps would an agent need
permission for?
:::

## Vibe coding

In early 2025 the phrase **vibe coding** became popular for a way of
working where you describe what you want, accept whatever the model
writes, run it, and describe the next thing, without reading the code.
If something breaks, you paste the error and accept the next attempt.
The code is a by-product; only the result on screen matters.

For a throwaway script or a prototype you will delete next week, that
can be fine. For anything that other people use, it fails in
predictable ways:

- **Nobody understands the code.** When it breaks in production, the
  person on call has never read it.
- **Security problems are invisible on screen.** A login form that
  accepts any password looks the same as one that checks it. SQL built
  by joining strings works perfectly until someone types a quote.
- **Small errors pile up.** Each accepted change is "mostly right". After
  fifty of them, the program is a set of special cases nobody chose.
- **There is no way back.** Without version control, a bad change cannot
  be undone cleanly.

This book uses Claude Code for most of the typing, but not for the
responsibility. The rules it follows:

1. **You own every line.** If Claude wrote it and you merged it, it is
   your code. You read the diff before you commit it (Chapter 20).
2. **Git records every step.** Each working state is a commit, so a bad
   change is one command away from being undone (Part 2).
3. **Tests define "done".** "It works on my screen" is not done. "The
   tests pass, and there is a test for this case" is (Chapter 18).
4. **Plans before large changes.** For anything that touches several
   files, you read and approve a plan first (Chapter 11).
5. **Scans before release.** You ask Claude to look for stability and
   security problems, and you check the findings yourself (Part 6).

Some people call this way of working agentic engineering, or just
programming with an agent. The name does not matter. What matters is
that the speed of the agent does not replace the judgement of the
developer.

::: note
None of these rules are specific to AI. They are the rules of working
in a team. An agent is a fast, tireless team member who has never seen
your project before every session starts, and who is sometimes
confidently wrong. You would review that person's pull requests too.
:::

## What Claude Code is good at

From the tasks in this book, Claude Code handles these well:

- **Reading an unfamiliar codebase** and explaining how it fits together.
  This is often the fastest way to start on a project you did not write
  (the Part 1 mini-project).
- **Boilerplate**: project layout, HTTP handlers, SQL schemas, test
  tables, configuration files.
- **Following a pattern that already exists.** "Add a delete handler
  like the create handler" works well, because the existing code shows
  the conventions.
- **Mechanical changes across many files**: renaming, moving code into a
  package, updating call sites.
- **Writing tests**, especially when you describe the cases.
- **Diagnosing failures** from a stack trace, a log, or a failing test,
  because it can run the code and add temporary output.
- **Reviewing**: finding bugs and security problems in a diff, when you
  ask it to look (Part 6).

## What it is bad at

- **Knowing what you want.** If the request is vague, Claude fills the
  gaps with guesses, and the guesses look plausible. Chapter 10 is about
  writing requests that leave fewer gaps.
- **Knowing your project's unwritten rules.** It starts each session
  without memory of the last one, except for what is written down in
  files such as `CLAUDE.md` (Chapter 12).
- **Very long sessions.** It works within a limited **context window**.
  When a session gets long, early details are summarised or dropped
  (Chapter 13).
- **Things it cannot check.** If there is no test and no way to run the
  code, it cannot tell whether a change works. It may still say that it
  does.
- **Recent or obscure APIs.** It may use a function from an older version
  of a library. The compiler catches some of this; the rest you catch in
  review.
- **Saying "I don't know".** It is more likely to produce an answer than
  to stop and ask. You can ask it to ask questions first (Chapter 11).

None of these are reasons not to use it. They are reasons to keep the
loop short, the tests real, and the commits small.

## Where Claude Code runs

The same agent is available in several places. This book uses the
terminal, because every other surface is built on the same ideas.

| Surface | What it is |
|---|---|
| Terminal (CLI) | The `claude` command in any terminal. All features. This book uses it |
| VS Code extension | Claude Code inside VS Code (and Cursor), with diffs shown in the editor |
| JetBrains plugin | Claude Code in IntelliJ IDEA, GoLand, PyCharm and others; needs the CLI installed |
| Desktop app | A window with visual diff review and several sessions side by side |
| Web | Claude Code at claude.ai/code, running in a cloud machine, with no local setup |
| Mobile | The Claude app on iOS and Android; can continue a session started on a computer |

Everything you learn in the terminal (prompts, plan mode, `CLAUDE.md`,
permissions, reviewing diffs) carries over to the others.

## The app in this book

From Part 4 on, you build **Snipbox**, a small web app for saving and
sharing text snippets, in Go with a SQLite database. It starts as a list
of snippets and grows accounts, private snippets, search, and pages.
Then, in Part 6, you scan a hastily extended version for stability and
security problems and have Claude fix what it finds. In Part 7 you build
and release it.

You do not need to know Go well; the book explains what the code does.
You do need to read it. That is the point.

## Homework

These problems need no software, only a text editor or paper.

::: homework
### Problem 1 — Good fit or not

Open `exercises/01/homework/01-tasks.txt`. It lists ten tasks. For each
one, write whether you would give it to Claude Code as it is, give it
with more information first, or not give it to Claude Code. Give one
reason per task.

### Problem 2 — Name the step

A session log follows. For each numbered line, write which step of the
loop (read, plan, act, check) it belongs to.

    1. Listed the files in internal/store/
    2. Opened store.go and store_test.go
    3. "The query in ListSnippets sorts by created, but two rows can
       have the same time. I will sort by id instead."
    4. Edited store.go: ORDER BY created DESC -> ORDER BY id DESC
    5. Ran: go test ./internal/store/
    6. Read the output: ok

### Problem 3 — Vibe or not

A colleague says: "I built our booking page with an AI in an afternoon.
I didn't look at the code, but I clicked through it and everything
works." Write three questions you would ask before that page goes live.
Use the list of failure modes in this chapter.

### Challenge — Your own rules

The five rules in this chapter are this book's. Write the rules you
would add for your own team (at least two), and one rule from this
chapter you think is too strict for a prototype, with a reason.
:::

Stuck or finished? Open the
[homework solutions page](01-what-claude-code-is-solutions.html).
