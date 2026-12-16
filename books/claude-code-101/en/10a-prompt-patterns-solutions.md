# 10a. Prompt patterns — Homework solutions

The solution files are in `exercises/10/homework/solutions/`. For
Problems 1 and 2 more than one answer is right; what matters is that the
pattern fits the situation and that the prompt ends in a check.

## Problem 1 — Which pattern

**How to think about it.** Ask two questions. Is the expected result
known? If yes, a test can describe it (patterns 1 and 2). If no, the
task needs a decision first (patterns 3, 4, 5). The remaining two
patterns belong to moments in the work, not to kinds of task: before a
commit (6) and at the end of a session (7).

**Worked solution.** See `solutions/10a-01-situations.txt`. In short:

| Situation | Pattern |
|---|---|
| 1. Title of 100 characters rejected | Reproduce, then fix |
| 2. Rate limiting, three possible ways | Options before code, then a plan |
| 3. Unknown project, add a field | Explore, then plan |
| 4. Full context at 18:00 | Handoff note, then a new session |
| 5. Pagination touched seven files | Review my diff |
| 6. "Some kind of folders" | Interview |

Situation 1 is a boundary bug, and the test should cover both sides of
the boundary: 100 accepted, 101 rejected. A test for 100 alone would
pass after a "fix" that removes the limit.

Situation 6 is the one where writing code early does the most damage.
Whatever Claude builds for "some kind of folders" becomes the design by
default, because it exists.

**Common mistakes.** Choosing "test first" for situation 2. Tests
describe behaviour you have decided; for rate limiting the behaviour
(how many attempts, per what, for how long) is the decision.

## Problem 2 — A bug report

**How to think about it.** The report contains an observation (download
in one browser, text in another) and a guess at a cause (Windows paths).
The prompt should pass on the observation and test the guess, not adopt
it. It should also stop before the fix: with two browsers behaving
differently, the cause may be in headers, not in Snipbox's handling of
backslashes, and you want to see the evidence first.

**Worked solution.** `solutions/10a-02-prompt.txt`:

```text
Bug report from a user: the raw view of a snippet whose body contains
Windows paths such as C:\Users\ana\notes.txt is offered as a download in
one browser and shown as text in another. Snippet id 41 on the server.

1. Before changing code, find out what the raw handler sends: write a
   handler test that creates a snippet with the body
   C:\Users\ana\notes.txt, requests /snippets/{id}/raw, and checks the
   status, the exact body, and the Content-Type header. Run it and show
   the output.
2. Tell me what the test shows and what you think causes the download.
   Do not change code until I answer.

Done when: the cause is explained with the test output as evidence.
```

This is a variant of the pattern: reproduce, then *explain*, then fix in
a second prompt. Use it when the bug may not be in the code at all.

**Common mistakes.** Copying snippet id 41 into the test. The test runs
on an empty test database; id 41 means something only on the server.
Also: asking Claude to look at the server's database. The prompt should
not send it to production data to reproduce a bug.

## Problem 3 — Evidence or claim

**How to think about it.** Evidence is something in the session that
you could check without trusting the author: command output, a diff, a
test run. Everything else is a claim, however likely.

**Worked solution.**

| # | Verdict | Why |
|---|---|---|
| 1 | Claim | The diff would show it |
| 2 | Claim | A name is not a run |
| 3 | Claim | No output shown |
| 4 | Claim | Only a test with multi-byte input shows it |
| 5 | Evidence, of the wrong thing | `go vet` does not run tests |
| 6 | Claim | Your judgement, not Claude's |

Follow-up prompt:

```text
Run go test -run TestCreateTitleTooLong -v ./... and go test ./... and
show both outputs. Add a case to the test with a title of 100 characters
of "é" (200 bytes) that must be accepted, and one of 101 that must be
rejected, and show that run too. Then show git diff.
```

Sentence 5 is the easy one to miss. It looks like evidence, and it is,
but for a different question.

## Challenge — Your own pattern

No fixed answer. Two examples readers often write:

- **Upgrade a dependency**: when a security advisory names a module you
  use. Prompt: read the changelog between the versions, list breaking
  changes that affect this code, upgrade, run the tests and
  `govulncheck`. Goes wrong when the upgrade pulls in other modules
  nobody looked at, or when a test is adjusted to the new behaviour
  without anyone deciding that the new behaviour is right.
- **Explain a failure in CI**: paste the log, ask for the first error
  and its cause before any fix. Goes wrong when the fix targets the last
  error in the log, which is usually a consequence of the first.
