# 13. The context window — Homework solutions

The solution files are in `exercises/13/homework/solutions/`.

## Problem 1 — Clear, compact or continue?

**How to think about it.** Ask two questions. Does the next step need
what is in the conversation? Is what is in the conversation still
correct and useful?

**Worked solution.**

| # | Situation | Choice | Why |
|---|---|---|---|
| 1 | Search committed, next: date format | `/clear` | Nothing from search helps with dates. The new task starts from `CLAUDE.md` and the prompt |
| 2 | Halfway through pagination, continue tomorrow | Stop now, `claude -c` tomorrow | The conversation is the state of the work. Writing a handoff note as well costs little and protects against a lost session |
| 3 | Fifth fix repeats the second | Handoff note, then `/clear` | The failed attempts are in the context and pull the answers back to them. A fresh session with the findings and the list of what failed |
| 4 | Nearly done, context mostly test output | `/compact` with instructions, for example "keep the validation rules decided, the files changed, and the names of failing tests; drop test output" | The task is nearly done, so the thread matters, but the output does not |
| 5 | Quick unrelated question | `/btw` | The answer is not added to the conversation |
| 6 | Implement yesterday's decision | `/resume` the old session, or a fresh session with the decision written down | If the old session is short and about this, resume it. If it is long, a fresh session with "We chose server-side sessions in SQLite because ..." is cleaner. Best: the decision is already in `spec.md` |

**Common mistakes.**

- Choosing `/compact` for situation 3. The summary keeps the failed
  approaches as "tried X, tried Y", and the reasoning that led to them
  stays. A handoff that you check yourself is better.

## Problem 2 — Handoff

**How to think about it.** Separate what was *learned* from what was
*done*. The most useful line in this log is the last one: `curl` shows
the body is correct and the header has no charset. Everything before it
was guessing.

**Worked solution.** `exercises/13/homework/solutions/02-handoff.md`
(25 lines). It states the finding first (the bytes are right, the
header lacks `charset=utf-8`), lists the three dead ends so they are not
repeated, and gives one next step with its test.

**Common mistakes.**

- Retelling the session in order. The new session does not need the
  story, it needs the conclusions.
- Leaving out the dead ends. Without them, a new session can propose
  the `_encoding` DSN parameter again.

## Problem 3 — Less output

**Worked solution.**

1. "Run `go test ./...` (without `-v`). If something fails, show me
   the failing test names and their messages only."
2. "Use a subagent to read the repository and report the architecture
   in under 30 lines: packages, what each does, how a request flows.
   Do not read the files into this conversation."
3. "Show me the last 50 lines of the log", or better: "Search the log
   for lines with `level=ERROR` from the last hour and show those."

Each version asks for the conclusion or a filtered part instead of the
raw material.

## Challenge — Measure

Results depend on the project. Typical observations: the second run
(after `/clear`) uses less of the plan per prompt, because each prompt
does not carry the old conversation. The diff is often more focused,
with fewer changes to code that was discussed earlier in the long
session. On a small, well-specified task the quality can be the same;
the difference grows with the length of the earlier session.
