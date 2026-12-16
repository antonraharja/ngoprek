# 33a. Hooks in detail — Homework solutions

The solution files are in `exercises/33/homework/solutions/`.

## Problem 1 — Exit code 2

**How to think about it.** Ask, for each event, whether there is still
something to block. Before a tool runs, the call can be refused. After
it ran, only Claude can be told. At the start of a session there is
nothing to refuse, so only you are told.

**Worked solution.**

| Event | Exit code 2 |
|---|---|
| `PreToolUse`, matcher `Bash` | The shell command does not run. Standard error goes to Claude as the reason |
| `PostToolUse`, matcher `Edit\|Write` | The edit has already happened. Standard error goes to Claude |
| `UserPromptSubmit` | The prompt is blocked |
| `Stop` | Claude does not stop. Standard error goes to Claude, which continues |
| `SessionStart` | Standard error is shown to you only |
| `Notification` | Ignored |

JSON printed with exit code 2 is not read at all. Claude Code reads JSON
only when the exit code is 0. With exit code 2, only standard error
counts.

**Common mistake.** Treating `PostToolUse` as a guard. To prevent an
edit, the hook has to run before it, in `PreToolUse`.

## Problem 2 — From exit code to JSON

**How to think about it.** The decision moves from the exit code into
`hookSpecificOutput`, the exit code becomes 0 so the JSON is read, and
`systemMessage` adds the line for you that exit code 2 could not give.

**Worked solution.** The end of
`exercises/33/homework/solutions/33a-02-block-env-json.sh`; the start,
which reads the file name and writes the log line, is unchanged:

```bash
# JSON is read only when the exit code is 0.
jq -n --arg name "$name" '{
  hookSpecificOutput: {
    hookEventName: "PreToolUse",
    permissionDecision: "deny",
    permissionDecisionReason: ("Reading " + $name + " is not allowed in this project. Ask the user for the value you need.")
  },
  systemMessage: ("Blocked a read of " + $name + ".")
}'
exit 0
```

Copied to `.claude/hooks/block-env.sh` in a Snipbox checkout, with the
two sample files from `exercises/33/` next to it:

```bash
.claude/hooks/block-env.sh < read-env-sample.json; echo "exit=$?"
.claude/hooks/block-env.sh < read-main-sample.json; echo "exit=$?"
cat .claude/security-events.log
```

Output:

    {
      "hookSpecificOutput": {
        "hookEventName": "PreToolUse",
        "permissionDecision": "deny",
        "permissionDecisionReason": "Reading .env is not allowed in this project. Ask the user for the value you need."
      },
      "systemMessage": "Blocked a read of .env."
    }
    exit=0
    exit=0
    {"time":"2026-12-16T05:52:54Z","event":"env_read_blocked","file":".env","session":"abc123"}

**Common mistakes.**

- Keeping `exit 2` after the JSON. The JSON is then ignored, and the
  standard error is empty, so Claude gets no reason.
- Building the JSON with `echo` and string pasting. A file name with a
  quote in it breaks the JSON; `jq -n --arg` escapes it.

## Problem 3 — A broken Stop hook

**How to think about it.** Run it in your head twice: once when the
tests fail and Claude tries again, once when Claude only answered a
question.

**Worked solution.** The four problems:

1. **No `stop_hook_active` check.** When Claude cannot fix the test,
   the hook blocks every stop until Claude Code's own limit of eight
   blocks in a row ends it.
2. **JSON with exit code 2.** The JSON is not read; standard error is
   empty. Tested with a failing test, the broken hook printed 244 bytes
   of JSON, 0 bytes on standard error, and exited with 2. Claude would
   be kept going without being told why.
3. **No `cd` to the project.** The tests run in whatever directory the
   hook starts in. Use `CLAUDE_PROJECT_DIR`.
4. **Tests on every stop.** A question about the code costs a full test
   run. Check `git status --porcelain` for changed Go files first.

A fifth, smaller one: the whole test output goes into the reason. Keep
the end of it with `tail`.

The fixed hook is `exercises/33/homework/solutions/33a-03-stop-tests.sh`,
the same as `33a-stop-tests.sh` on the page. It also reads standard input
once into a variable, because the input can be read only once.

## Challenge — Not on main

**How to think about it.** Two audiences: you get `systemMessage`,
Claude gets `additionalContext`. On any other branch the hook prints
nothing and exits 0.

**Worked solution.** `exercises/33/homework/solutions/33a-challenge-main-warning.sh`:

```bash
cd "${CLAUDE_PROJECT_DIR:-.}"
branch="$(git branch --show-current 2>/dev/null || true)"
[ "$branch" = "main" ] || exit 0

jq -n '{
  systemMessage: "This session started on main. Create a branch before changing files.",
  hookSpecificOutput: {
    hookEventName: "SessionStart",
    additionalContext: "The current branch is main. Do not commit to main. Before editing, propose a branch name and wait for the user."
  }
}'
exit 0
```

On `main` it prints the JSON; after `git switch -c search` it prints
nothing, exit code 0 both times. Register it under `SessionStart` with
the matcher `startup|resume`.

The instruction to Claude is context, not enforcement. To make commits
on `main` impossible, protect the branch on GitHub
([Chapter 32](32-claude-on-github.html)).
