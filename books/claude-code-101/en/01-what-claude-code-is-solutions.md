# 01. What Claude Code is — Homework solutions

There is no single right answer to most of these problems. What matters
is the reason behind each answer.

## Problem 1 — Good fit or not

**How to think about it.** Ask three questions about each task. Is it
clear what "done" means? Can the result be checked, by a build, a test,
or by reading it? Is it easy to undo if it goes wrong? A task that
passes all three is a good fit as it is. A task that fails the first
needs more information. A task that fails the third, or that needs a
decision only you can make, stays with you.

**Worked solution.** One possible answer is in
`exercises/01/homework/solutions/01-tasks.txt`. In short:

| Task | Answer | Main reason |
|---|---|---|
| 1 Explain a package | A | Read-only, nothing to undo |
| 2 "Make it faster" | B | No goal, no measurement |
| 3 Add `/healthz` like the others | A | Pattern to follow, easy to check |
| 4 PostgreSQL or SQLite | C | A decision that needs facts about your team and load |
| 5 Rename everywhere | A | Mechanical, checked by the build |
| 6 Find why a test fails | A | It can run the test and read the history |
| 7 Password into `config.go` | C | Secrets do not go into source files or prompts |
| 8 Validate the signup form | B | Which rules? Otherwise they are invented |
| 9 Tests for `Slugify` | A | Well-defined; better with listed cases |
| 10 Delete and release to production | C | Hard to undo, touches production |

**Common mistakes.** Marking task 2 as A. Claude will make *something*
faster, and report success, but you will not know whether it was the
thing that mattered. Marking task 4 as A because "it can compare
databases". It can list trade-offs, and that list can be useful input,
but the decision needs facts that are not in the repository.

## Problem 2 — Name the step

**How to think about it.** Reading collects information and changes
nothing. Planning is a decision, often written as a sentence. Acting
changes a file or runs something that changes state. Checking runs
something to find out whether the change worked.

**Worked solution.**

| Line | Step |
|---|---|
| 1 Listed files | Read |
| 2 Opened two files | Read |
| 3 "I will sort by id instead" | Plan |
| 4 Edited `store.go` | Act |
| 5 Ran `go test` | Check (running a command is also an action, but its purpose here is to check) |
| 6 Read the output | Check |

**Common mistake.** Calling line 5 "act". Running a command is a tool
use, so it does need permission, but in the loop it is the check. The
distinction matters later: in plan mode (Chapter 11), Claude may read
and run read-only commands, but not edit.

## Problem 3 — Vibe or not

**How to think about it.** Take the failure modes listed under "Vibe
coding" and turn each into a question that a click-through cannot
answer.

**Worked solution.** Any three of these, or similar:

1. Who on the team has read the code, and could fix it at night when it
   breaks?
2. What happens when two people book the same slot at the same moment?
3. Is there anything that stops one customer from seeing or cancelling
   another customer's booking?
4. Where is the data stored, and is there a backup?
5. Is it in version control, and can we go back to yesterday's version?
6. Are there tests? Which cases do they cover?
7. Does any form build SQL from what the user typed?

**Common mistake.** Asking only about features ("does it send a
confirmation email?"). Features are visible on screen. The questions
that matter here are about what is *not* visible.

## Challenge — Your own rules

**How to think about it.** Good team rules are checkable. "Write good
code" is not a rule; "every pull request has a test for the changed
behaviour" is.

**Example answer.** Rules to add:

- Claude does not run commands against production. Deploys go through CI.
- No new dependency without a short note in the pull request saying why.
- Every pull request description says which parts were written with an
  agent and which were reviewed line by line.

A rule that may be too strict for a prototype: "plans before large
changes". For a one-day spike that will be thrown away, writing and
approving a plan can take longer than the spike. The other rules,
especially git, still apply: a spike in version control can be
thrown away cleanly, or kept.
