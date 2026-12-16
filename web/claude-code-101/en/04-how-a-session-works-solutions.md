# 04. How a session works — Homework solutions

## Problem 1 — Name the tool

**How to think about it.** Ask of each line: does it only look, or does
it change something or reach outside the working folder? Looking is
allowed; changing and reaching out ask first.

**Worked solution.** Also in `exercises/04/homework/solutions/01-session.txt`.

| Line | Tool | Asks in default mode? |
|---|---|---|
| 1 Read main.go | Read | No |
| 2 Searched for "ParseFloat" | Search | No |
| 3 Ran `go test ./...` | Shell | Yes |
| 4 Updated main.go | Edit | Yes |
| 5 Created README.md | Write | Yes |
| 6 Fetched pkg.go.dev | Web | Yes |
| 7 Ran `git status` | Shell | Possibly not: some read-only commands run without asking |
| 8 Listed the files | Read | No |

**Common mistake.** Thinking `go test` is harmless and so never asks.
Claude Code cannot know what a command does in your project; a test
suite can delete files or call a server. Commands ask unless they are
on the read-only list or you allowed them (Chapter 14).

## Problem 2 — Rewind

**How to think about it.** The order is: change, check that the change
works, rewind, check that it is gone. Checking both times is the part
people skip.

**Worked solution.**

1. Prompt: "Add Kelvin as a third input unit: `300K` converts to
   Celsius. Update the tests. Run go test."
2. Approve the edits and the test run. Then, in your own terminal:

   ```bash
   go run . 300K
   ```

       26.9C

3. On an empty prompt, press Esc twice, choose the Kelvin prompt, and
   restore the code.
4. Check again:

   ```bash
   go run . 300K
   ```

       temps: "300K": unit must be C or F
       exit status 1

Something worth noticing in step 2: the original test says that `12K`
must be an error. Adding Kelvin makes that test fail:

    --- FAIL: TestConvert (0.00s)
        main_test.go:21: convert(12K): want an error

Claude has to change the bad-unit example to
a letter that is still invalid, such as `12X`. If Claude simply deleted
the check instead, the test no longer tests that bad units are
rejected. That is a change to read carefully in the diff: a test that
was weakened to make it pass.

## Problem 3 — Shell mode or prompt

**How to think about it.** Both run the same command. The difference
is who runs it and what goes into the conversation.

**Worked solution.** Any two of these:

- `!` runs immediately, without a permission prompt; "run the tests"
  makes Claude ask for permission to run the command.
- `!` does not use the model to decide what to run, so it is faster and
  uses fewer tokens.
- With the prompt, Claude chooses the command (it may add `-v`, or run
  `go vet` too) and comments on the result. With `!` you get only the
  output.
- In both cases the output ends up in the conversation, so a later
  prompt can refer to it.

## Problem 4 — Interrupt

**How to think about it.** Esc stops the next step, not the previous
ones.

**Worked solution.** A redirecting prompt:

```text
Stop. Do not use cobra or any other library. Keep the program as it is and
add one flag, -precision, for the number of decimals in the output. Update
the tests and run them.
```

Anything Claude changed before you pressed Esc is still changed. If it
had already edited `go.mod` or a file, you see that in the next answer
or with `git status` later. Use rewind to remove those changes, or tell
Claude to revert them.

**Common mistake.** Pressing Esc and assuming nothing happened. Check
the files, or rewind.

## Challenge — When rewind cannot help

**How to think about it.** Think about what a checkpoint records (the
edits Claude makes in this session, on this computer) and what it does
not.

**Worked solution.** Any three of these, with the reason:

1. **A shell command deleted or rewrote files** (`rm`, `go mod tidy`, a
   code generator). Checkpoints track Claude's file edits, not what
   commands do. A commit has the files.
2. **You changed the files yourself** in your editor between prompts.
   Those changes are not Claude's edits. A commit records them.
3. **The change is from last week**, in a session long finished. A Git
   history goes back to the first commit.
4. **Someone else needs the old version**: a colleague, a CI server, a
   production rollback. Checkpoints are local to your session; commits
   can be pushed and shared.
5. **You need to know why something changed.** A checkpoint has no
   message; a commit does.
