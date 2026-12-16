# 33a. Hooks in detail

[Chapter 33](33-extending-claude-code.html) wrote two hooks: `gofmt`
after every edit, and a guard against reading `.env`. Both answered with
an exit code. This page looks at the whole interface: what a hook
receives, the two ways it can answer, what exit code 2 does for each
event, timeouts, and how to test and debug a hook before Claude ever
runs it. It ends with three more hooks for Snipbox: one that freezes the
tests during a fix, one that runs the tests before Claude may finish,
and one that tells Claude the state of the repository when a session
starts.

The details were checked against Claude Code 2.1.348 and the hooks
reference at `https://code.claude.com/docs/en/hooks`. The scripts and
sample inputs are in `exercises/33/practice/`. They need `jq`.

## What a hook receives

Every hook gets one JSON object on standard input. Some fields are
common to all events:

| Field | Content |
|---|---|
| `session_id` | The session |
| `transcript_path` | The file with the conversation |
| `cwd` | The current directory |
| `permission_mode` | `default`, `plan`, `acceptEdits`, `auto`, `dontAsk` or `bypassPermissions` |
| `hook_event_name` | The event, for example `PreToolUse` |
| `agent_id`, `agent_type` | Present when the hook runs inside a subagent |

Each event adds its own fields. `PreToolUse` adds `tool_name`,
`tool_input` (the arguments of the tool call; for the file tools,
`tool_input.file_path`) and `tool_use_id`. `Stop` adds
`stop_hook_active` and `last_assistant_message`. For the fields of other
events, such as the result of a tool in `PostToolUse` or the text of a
prompt in `UserPromptSubmit`, read the event's section in the hooks
reference; this page does not use them.

The environment variable `CLAUDE_PROJECT_DIR` holds the directory the
session started in. Hooks use it to find the project, because the
current directory can change during a session.

The fastest way to see real input is a hook that only records it.
`33a-dump-input.sh`:

```bash
#!/usr/bin/env bash
# Debugging hook: append the JSON that Claude Code sends to a log file,
# then do nothing else. Attach it to any event to see its input.
set -euo pipefail

log="${CLAUDE_PROJECT_DIR:-.}/.claude/hook-input.log"
cat >>"$log"
echo >>"$log"
exit 0
```

Attach it to an event for a few minutes, do something in the session,
and read `.claude/hook-input.log`. Copy one of the lines into a file:
that is your test input. Then remove the hook; the log can contain file
paths and prompts.

## Two ways to answer

A hook answers either with its **exit code and standard error**, as in
Chapter 33, or with a **JSON object on standard output**. Claude Code
reads the JSON only when the exit code is 0.

Exit codes:

- **0**: success. If standard output is JSON, it is read.
- **2**: a blocking error. What it blocks depends on the event (next
  section). Standard error is the message.
- **anything else**: a non-blocking error. Claude Code goes on.

JSON output fields:

| Field | Meaning |
|---|---|
| `continue` | `false` ends Claude's turn. Default `true` |
| `stopReason` | The text shown when `continue` is `false` |
| `systemMessage` | A warning shown to you, the user |
| `decision`, `reason` | `"block"` and the reason, for events such as `PostToolUse`, `Stop` and `UserPromptSubmit` |
| `hookSpecificOutput` | Fields for one event. Must contain `hookEventName` |

Inside `hookSpecificOutput`:

- `permissionDecision` and `permissionDecisionReason` for `PreToolUse`.
  `"deny"` refuses the tool call and gives Claude the reason. The hooks
  reference lists the other values.
- `additionalContext` adds text to Claude's context. `SessionStart`,
  `UserPromptSubmit`, `PreToolUse`, `PostToolUse` and `Stop` are among
  the events that accept it.

`continue: false` on its own does not refuse a `PreToolUse` call; to
refuse it, return `permissionDecision: "deny"` as well.

JSON is the better answer when you want more than one effect: refuse the
call, give Claude a reason, and show yourself a line, all at once.

## Exit code 2, event by event

| Event | What exit code 2 does |
|---|---|
| `PreToolUse` | Blocks the tool call |
| `UserPromptSubmit` | Blocks the prompt |
| `Stop`, `SubagentStop` | Claude does not stop; standard error goes to Claude, and it continues |
| `PostToolUse` | Standard error goes to Claude. The tool has already run |
| `PreCompact` | Blocks the compaction |
| `SessionStart`, `SessionEnd` | Standard error is shown to you only |
| `Notification` | The exit code is ignored |

The `PostToolUse` row explains the `gofmt` hook of Chapter 33: exit 2
cannot undo the edit, but it puts the error in front of Claude, which is
enough to get the file fixed.

## Timeouts and parallel hooks

Every handler accepts `timeout`, in seconds. A command hook that does
not set one gets 600 seconds; `UserPromptSubmit` hooks get 30. A hook
that runs the test suite should set a limit that fits your tests; a
hook that checks a file name should set a small one.

All hooks that match an event **run in parallel**. Two `PostToolUse`
hooks on `Edit|Write` do not run one after the other, so one cannot rely
on the other's result. The same handler configured in two settings files
runs once.

`/hooks` lists every configured hook, labelled with where it comes from
(user, project, local, plugin or session), and shows its command and
file. It only shows; you change hooks in the settings files.

## Freezing the tests

A known bad habit of a coding agent under pressure: a test fails, and
the test gets changed instead of the code. While you fix a bug, you may
want the tests fixed in place. `33a-freeze-tests.sh` refuses edits to
`*_test.go` while the file `.claude/tests-frozen` exists:

```bash
#!/usr/bin/env bash
# PreToolUse hook for Edit and Write: while .claude/tests-frozen exists,
# refuse edits to *_test.go files, with a JSON answer. Needs jq.
set -euo pipefail

input="$(cat)"
file="$(jq -r '.tool_input.file_path // empty' <<<"$input")"

case "$file" in
*_test.go) ;;
*) exit 0 ;;
esac
[ -e "${CLAUDE_PROJECT_DIR:-.}/.claude/tests-frozen" ] || exit 0

jq -n --arg file "$file" '{
  hookSpecificOutput: {
    hookEventName: "PreToolUse",
    permissionDecision: "deny",
    permissionDecisionReason: ("Tests are frozen while a fix is in progress. Do not edit " + $file + "; change the code under test instead.")
  },
  systemMessage: ("Blocked an edit to " + $file + " (tests are frozen).")
}'
exit 0
```

`touch .claude/tests-frozen` before the fix, `rm` it after. Tested with
the sample inputs, in a Snipbox checkout with the hooks in
`.claude/hooks/`:

```bash
export CLAUDE_PROJECT_DIR=$PWD
.claude/hooks/freeze-tests.sh < 33a-edit-test-sample.json; echo "exit=$?"
touch .claude/tests-frozen
.claude/hooks/freeze-tests.sh < 33a-edit-test-sample.json; echo "exit=$?"
.claude/hooks/freeze-tests.sh < 33a-edit-main-sample.json; echo "exit=$?"
```

Output:

    exit=0
    {
      "hookSpecificOutput": {
        "hookEventName": "PreToolUse",
        "permissionDecision": "deny",
        "permissionDecisionReason": "Tests are frozen while a fix is in progress. Do not edit /home/ana/snipbox/store_test.go; change the code under test instead."
      },
      "systemMessage": "Blocked an edit to /home/ana/snipbox/store_test.go (tests are frozen)."
    }
    exit=0
    exit=0

Unfrozen, nothing happens. Frozen, the edit to the test is refused with
a reason for Claude and a line for you. An edit to `store.go` passes.

## Tests before Claude finishes

A `Stop` hook runs when Claude is about to end its turn. Answering
`decision: "block"` with a reason keeps it working, with the reason as
its next instruction. `33a-stop-tests.sh` runs `go test ./...` when Go
files have changed since the last commit:

```bash
#!/usr/bin/env bash
# Stop hook: when Go files have changed, run the tests before Claude
# may finish its turn. Needs jq and git.
set -euo pipefail

input="$(cat)"

# Claude is already continuing because of this hook: let it stop,
# so a test that cannot be fixed does not keep the turn going.
if [ "$(jq -r '.stop_hook_active // false' <<<"$input")" = "true" ]; then
	exit 0
fi

cd "${CLAUDE_PROJECT_DIR:-.}"

# Nothing to test when no Go file differs from the last commit.
if [ -z "$(git status --porcelain -- '*.go' 'go.mod' 'go.sum')" ]; then
	exit 0
fi

if out="$(go test ./... 2>&1)"; then
	exit 0
fi

jq -n --arg out "$(tail -n 30 <<<"$out")" '{
  decision: "block",
  reason: ("go test ./... fails. Fix the cause before finishing:\n" + $out)
}'
exit 0
```

Three parts of it are there to prevent loops and waste:

- **`stop_hook_active`** is `true` when Claude is already continuing
  because of a Stop hook. The script then lets it stop. Without the
  check, a test Claude cannot fix keeps the turn going. Claude Code has
  its own limit, overriding a Stop hook that blocks eight times in a row
  without a tool call in between, but a hook should not depend on it.
- **The `git status` check** skips the tests when no Go file changed, so
  answering a question does not cost a test run.
- **`tail -n 30`** keeps the reason short. The failing test names and
  messages are at the end of the output.

Tested on a Snipbox checkout, first unchanged, then with the empty-title
check removed from `handlers.go`:

```bash
.claude/hooks/stop-tests.sh < 33a-stop-sample.json; echo "exit=$?"
sed -i 's/if title == "" || utf8/if utf8/' handlers.go
.claude/hooks/stop-tests.sh < 33a-stop-sample.json; echo "exit=$?"
.claude/hooks/stop-tests.sh < 33a-stop-active-sample.json; echo "exit=$?"
git checkout handlers.go
```

Output:

    exit=0
    {
      "decision": "block",
      "reason": "go test ./... fails. Fix the cause before finishing:\n--- FAIL: TestCreateValidation (0.00s)\n    --- FAIL: TestCreateValidation/empty_title (0.00s)\n        handlers_test.go:98: got 303, want 422\nFAIL\nFAIL\texample.com/snipbox\t0.007s\nFAIL"
    }
    exit=0
    exit=0

The configuration sets a timeout that leaves room for the test suite:
`"timeout": 300`.

## Context at the start

`SessionStart` hooks run when a session starts. Their matcher selects
how it started: `startup`, `resume`, `clear` or `compact`.
`33a-session-context.sh` gives Claude the branch, the last commits and
the uncommitted files through `additionalContext`:

```bash
#!/usr/bin/env bash
# SessionStart hook: give Claude the branch, the last commits and the
# uncommitted files at the start of a session. Needs jq and git.
set -euo pipefail

cd "${CLAUDE_PROJECT_DIR:-.}"
git rev-parse --is-inside-work-tree >/dev/null 2>&1 || exit 0

branch="$(git branch --show-current)"
commits="$(git log --oneline -5)"
changes="$(git status --short)"

context="Branch: ${branch:-(detached HEAD)}
Last commits:
${commits}
Uncommitted files:
${changes:-(none)}"

jq -n --arg context "$context" '{
  hookSpecificOutput: {
    hookEventName: "SessionStart",
    additionalContext: $context
  }
}'
exit 0
```

Tested with one uncommitted change, printing only the context:

```bash
.claude/hooks/session-context.sh < 33a-session-start-sample.json | jq -r .hookSpecificOutput.additionalContext
```

Output:

    Branch: main
    Last commits:
    bd53dea Add raw view
    58ec306 Snipbox v1
    Uncommitted files:
     M store.go

The matcher in the configuration is `startup|clear|compact`: after
`/clear` and after a compaction the context is new and the summary of
the repository is worth adding again.

## The configuration

`exercises/33/practice/33a-settings.json`, to merge into the `hooks` part
of `.claude/settings.json`:

```json
{
  "hooks": {
    "SessionStart": [
      {
        "matcher": "startup|clear|compact",
        "hooks": [
          {
            "type": "command",
            "command": "\"$CLAUDE_PROJECT_DIR\"/.claude/hooks/session-context.sh",
            "timeout": 10
          }
        ]
      }
    ],
    "PreToolUse": [
      {
        "matcher": "Edit|Write",
        "hooks": [
          {
            "type": "command",
            "command": "\"$CLAUDE_PROJECT_DIR\"/.claude/hooks/freeze-tests.sh",
            "timeout": 10
          }
        ]
      }
    ],
    "Stop": [
      {
        "hooks": [
          {
            "type": "command",
            "command": "\"$CLAUDE_PROJECT_DIR\"/.claude/hooks/stop-tests.sh",
            "timeout": 300
          }
        ]
      }
    ]
  }
}
```

`Stop` is not about a tool, so its entry has no matcher. The path is quoted because a
project folder can contain spaces.

## Debugging a hook

When a hook does not seem to work, check in this order:

1. **Is it loaded?** `/hooks` shows it, or does not.
2. **Does the matcher match?** `Edit|Write` matches the tool names
   exactly. A matcher with other characters is a regular expression.
3. **Does it run on its own?** Pipe a sample input to it, as above, and
   look at the exit code. Is the script executable (`chmod +x`)? Is `jq`
   installed?
4. **Is the input what you think?** Use the dump hook.
5. **Is the JSON read?** Only with exit code 0. A hook that prints JSON
   and exits 2 sends only its standard error, which is often empty.

A hook that crashes counts as a non-blocking error. Fed something that
is not JSON:

```bash
echo 'not json' | .claude/hooks/freeze-tests.sh; echo "exit=$?"
```

Output:

    jq: parse error: Invalid numeric literal at line 1, column 4
    exit=5

Exit code 5 is not 2, so Claude Code continues and the edit is not
refused. A guard hook that breaks **fails open**. That is one more reason
to keep the deny rules of [page 14a](14a-a-permission-setup.html) next to
any guard hook.

## Hooks and security

- A hook runs with your rights, on every matching event, without a
  prompt. A project's `.claude/settings.json` can add hooks; read it and
  every script it names before you start Claude Code in a repository you
  did not write.
- The input is data from the session, which can contain text from files
  and web pages. Quote every variable, use `--` before file names, and
  never pass input to `eval` or `sh -c`.
- Keep hooks short and give them a timeout. A slow hook slows every
  matching event.
- Log what a guard hook refuses, as `block-env.sh` does, and treat the
  log as a security log: it shows what was attempted.

::: try-this
Attach `33a-dump-input.sh` to `PreToolUse` with the matcher `Bash`, ask
Claude to run `go vet ./...`, and read `.claude/hook-input.log`. Which
field holds the command? Remove the hook afterwards.
:::

## Homework

::: homework
### Problem 1 — Exit code 2

`exercises/33/homework/33a-01-exit-codes.txt` lists six events. For each,
what happens when a hook prints a message on standard error and exits
with code 2? And what happens to JSON printed with exit code 2?

### Problem 2 — From exit code to JSON

`exercises/33/homework/33a-02-block-env.sh` is the `.env` guard of
Chapter 33. Rewrite it to answer with a JSON permission decision, with a
reason for Claude and a line for you, and keep the log line. Test it with
`read-env-sample.json` and `read-main-sample.json` from `exercises/33/`.

### Problem 3 — A broken Stop hook

`exercises/33/homework/33a-03-broken-stop.sh` should keep Claude working
until the tests pass. It has four problems. Find them, fix them, and test
the result with a failing test.

### Challenge — Not on main

Write a `SessionStart` hook that, when the session starts on the branch
`main`, shows you a warning and tells Claude to propose a branch before
editing anything. On any other branch it does nothing.
:::

Stuck or finished? Open the
[homework solutions page](33a-hooks-in-detail-solutions.html).
