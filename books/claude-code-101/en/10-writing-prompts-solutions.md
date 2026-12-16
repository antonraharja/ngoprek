# 10. Writing prompts — Homework solutions

The solution files are in `exercises/10/homework/solutions/`. There is
more than one good prompt for each problem. Compare the parts, not the
wording.

## Problem 1 — Find the missing parts

**How to think about it.** Go through the five parts for each prompt and
ask: if I gave this to a new colleague, which question would they ask
first?

**Worked solution.**

| Prompt | Missing |
|---|---|
| 1. make the snippet page nicer | Everything except a vague goal. "Nicer" is not a behaviour. No context, constraints, done condition or verification |
| 2. Add a delete button | Context (who may delete? v1 has no accounts), constraints, done, verify |
| 3. The tests are failing | Context (the output), constraints (may it change the tests?), done |
| 4. Add a /healthz endpoint | Goal is clear and there is a verification command, but no definition of what it returns or when it fails, and no test for it |
| 5. Moving the database | Context is good. The goal ("update the code") is vague, there are no constraints and no definition of done |

Prompt 5 is the opposite of prompt 1: it has the context and lacks the
task. Both need a second round of questions before anyone can start.

## Problem 2 — Rewrite

**How to think about it.** Write the goal as behaviour. Add the
constraint that protects what you care about. End with the command.

**Worked solution.** See `exercises/10/homework/solutions/02-rewrites.txt`.
Two of the rewrites are worth a comment.

Prompt 2 turned out not to be a code change. Snipbox v1 has no
accounts, so a delete button means anyone can delete anything. Writing a
precise prompt made the problem visible before Claude wrote the button.
This happens often: when you cannot write the definition of done, the
task is not ready.

Prompt 3 has an escape hatch: "If a test itself looks wrong, stop and
tell me why before changing it." This allows the case where the test is
the bug, while keeping the decision with you.

**Common mistakes.**

- A definition of done that cannot be checked: "the code is clean",
  "it works well".
- A verification command that does not test the change. `go build`
  proves that the code compiles, not that search finds anything.

## Problem 3 — Guesses

**How to think about it.** Read the code line by line and mark every
literal: strings, numbers, durations. For each, ask whether the prompt
said it.

**Worked solution.** See `exercises/10/homework/solutions/03-guesses.txt`.
The prompt specified none of the values: two defaults, two timeouts, and
the way a failed start is reported. Leaving out `ReadHeaderTimeout` is a
decision too, and a common one in generated Go servers. Part 6 comes
back to it ([Chapter 25](25-stability-scan.html)).

The rewrite makes both flags required with no defaults, and moves the
timeouts to a separate task, so they get their own prompt and their own
review.

**Common mistakes.**

- Listing only the defaults and missing the timeouts.
- Rewriting the prompt with your own guessed values ("use port 8080")
  instead of asking whoever decides.

## Challenge — Questions first

A prompt:

```text
I want snippets that expire. Before writing code, interview me about
this feature, one question at a time. When you have the answers, write
them as a short section for spec.md and stop.
```

Questions you can expect, in some order:

- Is expiry optional per snippet, or does every snippet expire?
- Who sets it: the author when creating, later when editing, or both?
- Which choices: fixed durations (1 hour, 1 day, 1 week) or any date?
- Is there a maximum?
- What happens at expiry: deleted from the database, or hidden and kept?
  If deleted, by what (a background job, or on the next read)?
- What does a visitor see for an expired snippet: 404 or "expired"?
- Does the list page hide expired snippets immediately?
- Does `/raw` follow the same rule?
- Which time zone is shown?

If Claude asks fewer than five of these, that is fine; the point is that
it asks before deciding. If it starts writing code instead, the prompt
did not say clearly enough to stop. "Do not write code until I say
so" is the fix.
