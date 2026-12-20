# 13. The context window

Claude reads the whole conversation every time it answers: your
prompts, its own replies, every file it opened, every command output.
All of that together is the **context**, and the amount the model can
take in at once is the **context window**. It is large, but it is not
unlimited, and how you use it changes the quality of the work.

This chapter is about keeping the context useful: what fills it, how to
see it, and when to empty it.

## What fills the context

At the start of a session, before your first prompt, the context
already holds:

- Claude Code's own instructions and the descriptions of its tools.
- Your memory files: `~/.claude/CLAUDE.md`, the project `CLAUDE.md`,
  rules without `paths:`, the start of auto memory
  ([Chapter 12](12-claude-md-and-memory.html)).
- Descriptions of skills, subagents and MCP tools that are installed
  ([Chapter 33](33-extending-claude-code.html)).

Then, as you work, every turn adds:

- your prompt,
- every file Claude reads, in full or in the part it read,
- every command and its output: a `go test -v` run with 300 lines of
  output is 300 lines of context,
- every edit,
- Claude's replies.

Nothing is removed by itself until the window is nearly full. A session
in which Claude read twenty files, ran the tests ten times and tried
three approaches to a bug carries all of that into the next prompt,
including the approaches that failed.

## Why it matters

A full context is not only a cost question. It changes the answers:

- **Old information competes with new.** If Claude read `store.go` an
  hour ago and you have since changed it, both versions may be in the
  context. It usually knows which one is current; not always.
- **Failed attempts stay.** After three wrong approaches, the fourth is
  written next to the record of the first three.
- **Instructions get diluted.** A rule in `CLAUDE.md` is one paragraph
  among thousands of lines of tool output.
- **It costs more.** Every turn sends the whole context. A long session
  uses more of your plan's limits or, with API billing, more tokens.
  `/usage` shows how much.

## Seeing it: /context

```text
/context
```

shows a grid of the context window, coloured by what uses it: system
prompt and tools, memory files, the conversation, free space. Run it
after a few tasks and you will see the conversation part grow.

```text
/context all
```

adds the detail, including the list of memory files that were loaded.

## Emptying it: /clear

```text
/clear
```

starts a new conversation in the same terminal. The context goes back
to its starting state: system prompt, tools, memory files. Your files
on disk are untouched; only the conversation is gone. You can give the
old conversation a name for later: `/clear search-work`.

Use `/clear` between unrelated tasks. The search feature is done and
committed; the next task is the date format. Nothing from the search
work helps with dates, so start clean.

This is the most useful habit in this chapter, and the one people skip
most. A new task in a fresh context starts with only `CLAUDE.md`, the
spec and your prompt, which is what you want Claude to work from.

## Shrinking it: /compact

Sometimes you are in the middle of a task and the context is large, but
you do not want to lose the thread. `/compact` replaces the
conversation so far with a summary:

```text
/compact
```

You can say what the summary should keep:

```text
/compact Keep the decision to escape LIKE wildcards, the list of files
changed, and the failing test name. Drop the test output.
```

A summary loses detail. The exact error text, the order of what was
tried, a remark you made in passing: any of these can disappear. If a
detail matters, say so in the instructions, or write it to a file
before compacting.

When a session gets long, Claude Code also compacts by itself. That
summary is written without your instructions. If you see a session
approaching the limit, compacting with instructions yourself, or
clearing, gives you control over what is kept.

## Going back: /resume and --continue

Conversations are saved. To go back to one:

```bash
claude -c                 # continue the most recent conversation in this directory
claude -r                 # pick one from a list
claude -r search-work     # resume one by name or ID
```

Inside a session, `/resume` opens the same list, or takes a name.

Resuming brings back the whole old context, large as it was. That is
right when you stopped in the middle of a task (end of the day, a
meeting) and want to continue. It is wrong when the old conversation
was about something else.

## Keeping the main context small

### Ask for less output

Command output is often the largest item. Ask for what you need:

```text
Run go test ./... and show me only the failing tests.
```

Claude can run commands with less output on its own (`go test ./...`
instead of `go test -v ./...`) if `CLAUDE.md` says so, or if you ask.

### Let a subagent search

A **subagent** is a second Claude with its own, separate context.
Claude Code can hand a task to a subagent, which does the work and
returns only its conclusion. The built-in **Explore** subagent is made
for searching a codebase: it can read thirty files, and the main
conversation gets a paragraph saying where the thing is.

You can ask for it directly:

```text
Use a subagent to find every place where Snipbox writes to the
database, and report the function names and files. Do not read the
files into this conversation.
```

The cost is the same or higher in total tokens, but the main context,
the one your next prompts depend on, stays small. Subagents of your own
come in [Chapter 33](33-extending-claude-code.html).

### Side questions

`/btw` asks a quick question without adding it to the conversation:

```text
/btw what does SQLite's LIKE do with non-ASCII letters?
```

The answer is shown, and the conversation continues as if you had not
asked.

## Signs that a session has drifted

Start fresh when you notice:

- Claude repeats a fix that already failed.
- It refers to code that you have since changed or deleted.
- It forgets a rule it was following earlier.
- Its answers get longer and more hedged.
- You have spent more prompts correcting than the task should take.

The temptation is to keep correcting. Each correction adds to the
context that caused the problem. One fresh start with a good prompt is
usually faster than five more corrections.

## The handoff note

Before `/clear` in the middle of a task, write down what the next
session needs. Ask Claude to do it:

```text
Write a handoff note to notes/handoff.md for someone who continues this
task in a new session: the goal, what is done, what was tried and did
not work (and why), the current failing test with its exact output,
and the next step. Under 40 lines.
```

Then `/clear`, and start the new session with:

```text
Read @notes/handoff.md and continue from the next step.
```

The new session gets the conclusions without the path that led to them.
The file is also a record for you. Do not commit it unless it is
useful to the team; a `notes/` line in `.gitignore`, or in
`CLAUDE.local.md` instructions, keeps it local.

`exercises/13/handoff-example.md` is an example from the search feature.

::: try-this
In a session where you have done a few tasks, run `/context`. Then run
`/clear` and `/context` again. Compare the size of the conversation
part. That difference is sent with every prompt you would have written
in the old session.
:::

## A rhythm for working

Put together, a day with Claude Code looks like this:

1. Start a session for one task. `CLAUDE.md` and the spec are loaded.
2. Plan if the task is larger than a few lines ([Chapter 11](11-plan-mode-and-specs.html)).
3. Implement, test, review the diff, commit ([Chapter 19](19-small-steps.html)).
4. `/clear`.
5. Next task.

Long sessions are not wrong, but they should be long because one task
is large, not because several tasks were never separated.

## More on this chapter

Two pages go deeper, with more examples and homework:

- [13a Working in parallel](13a-working-in-parallel.html)
- [13b Several terminals, one repository](13b-several-terminals.html)

## Homework

::: homework
### Problem 1 — Clear, compact or continue?

`exercises/13/homework/01-situations.txt` describes six situations.
For each, choose `/clear`, `/compact` (with what instructions),
`claude -c` / `/resume`, or carry on, and say why.

### Problem 2 — Handoff

`exercises/13/homework/02-session-log.txt` is a shortened log of a long
session that went wrong. Write the handoff note a new session needs.
Under 30 lines.

### Problem 3 — Less output

Rewrite these three prompts so that they put less into the context
without losing what you need:

1. "Run the tests with -v and tell me what you see."
2. "Read all the files in the repository and explain the architecture."
3. "Show me the whole log file."

### Challenge — Measure

In a project of your own, do the same small task twice: once at the end
of a long session, once after `/clear`. Compare `/usage` before and
after each, and compare the diffs. Was there a difference in quality?
:::

Stuck or finished? Open the
[homework solutions page](13-the-context-window-solutions.html).
