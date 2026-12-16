# 33. Extending Claude Code

By now you repeat some things in every session. You type the same
release checklist, you ask for the same kind of security review, you run
`gofmt` after Claude forgets to. Claude Code has four ways to make that
part of the project:

| Extension | What it is | Where | Who starts it |
|---|---|---|---|
| Skill | Instructions, loaded when needed | `.claude/skills/<name>/SKILL.md` | You (`/name`) or Claude |
| Subagent | A separate Claude with its own context, tools and instructions | `.claude/agents/<name>.md` | Claude, or you by asking for it |
| Hook | A command that runs on an event, every time | `.claude/settings.json` | Claude Code itself |
| MCP server | A program that gives Claude new tools | `.mcp.json` or `claude mcp add` | Claude, when it needs the tool |

Plugins package any of these for others to install.

The difference that matters most: skills, subagents and MCP tools are
used when Claude decides to use them. Hooks run whether Claude decides
or not. [Chapter 12](12-claude-md-and-memory.html) said that `CLAUDE.md`
is context, not enforcement; a hook is enforcement.

The examples are in `projects/06-snipbox-release/finished/dot-claude/`.
Rename `dot-claude` to `.claude` in your repository.

::: note
The hook scripts in this chapter were run with the sample input shown.
The skill, the subagent, the settings and the MCP configuration follow
the official documentation, but no Claude Code session was run with them
for this book. Check `/help`, `/hooks` and `/mcp` in your version.
:::

## Skills

A skill is a folder with a `SKILL.md` file: YAML front matter, then
instructions in Markdown. Only the name and description are in the
context at the start of a session. The rest is loaded when the skill is
used, so a long checklist costs nothing until it is needed. That makes a
skill a better place than `CLAUDE.md` for a procedure you need once a
week.

Skills live in:

- `.claude/skills/<name>/SKILL.md`: this project, shared through Git;
- `~/.claude/skills/<name>/SKILL.md`: all your projects;
- inside a plugin.

Older Claude Code versions had custom commands in `.claude/commands/`.
They still work and are now handled as skills.

### A release check

The release order from [Chapter 31](31-versions-and-releases.html) has
eleven checks before a tag. `dot-claude/skills/release-check/SKILL.md`:

```text
---
name: release-check
description: Check that Snipbox is ready to be released as a given version. Use before tagging a release.
argument-hint: "[version, for example 1.1.0]"
disable-model-invocation: true
---

Check whether this repository is ready to release version $ARGUMENTS.
If no version was given, stop and ask for one. Do not change any file,
do not commit, tag or push. Report only.

Check, in this order, and report each as PASS or FAIL with the evidence:

1. `git status --porcelain` prints nothing.
...
10. `go run golang.org/x/vuln/cmd/govulncheck@v1.11.0 ./...` reports no
    vulnerabilities.
11. `CGO_ENABLED=0 go build -trimpath -ldflags "-X main.version=$ARGUMENTS" -o /dev/null .`
    succeeds.

End with one line: READY or NOT READY, and the failed checks.
```

The front matter:

- `name` is the command: `/release-check 1.1.0`.
- `description` tells Claude what the skill is for. It is always in the
  context, so keep it short and specific.
- `argument-hint` is shown when you type the command.
- `disable-model-invocation: true`: only you can start it. A release
  check should run when you decide, not when Claude thinks a release
  might be coming.
- `$ARGUMENTS` is replaced by what you type after the command.

The opposite setting, `user-invocable: false`, makes a skill that only
Claude uses, for knowledge it should load by itself when relevant, such
as how the project's database migrations work.

The body is a prompt, and the rules of [Chapter 10](10-writing-prompts.html)
apply: an explicit limit ("report only"), checks that each have evidence,
and a fixed format for the result. "Make sure the release is ready" would
leave every one of those to chance.

Prompt 2 in `exercises/33/prompts.txt` has Claude write this skill. Read
every check it lists and compare with the release order of
[Chapter 31](31-versions-and-releases.html) before you commit it.

## Subagents

A subagent is a separate Claude instance that the main session hands a
task to. It starts with an empty context plus its own instructions, does
the work, and returns only its result. Two uses:

- **Keeping the main context small.** A search through fifty files
  happens in the subagent's context, and the main session gets the
  answer, as in [Chapter 13](13-the-context-window.html).
- **A narrower role.** A subagent can have fewer tools and a fixed
  instruction. A reviewer that cannot edit files cannot "fix" what it
  finds while reviewing.

Claude Code has built-in subagents, such as Explore for read-only search
and Plan for planning. Your own go in `.claude/agents/<name>.md` (this
project) or `~/.claude/agents/<name>.md` (all projects).

### A read-only security reviewer

`dot-claude/agents/security-reviewer.md`:

```text
---
name: security-reviewer
description: Read-only security review of Snipbox code. Use after changes to handlers, authentication, sessions, SQL or templates, or when asked for a security review.
tools: Read, Grep, Glob
model: inherit
---

You review the Snipbox Go web app for security problems. You can read
files; you cannot edit them or run commands. Do not suggest that you
will fix anything.

Check at least:

- SQL: every query uses `?` parameters; no SQL text built from input,
  including `ORDER BY` and `LIMIT`.
...
Report each finding as: file:line, category, severity (high, medium,
low), what an attacker can do, and the fix. ...
```

- `name` and `description` are required. The description says when to
  use it; Claude reads it to decide whether to delegate.
- `tools: Read, Grep, Glob`: the subagent can read and search, nothing
  else. No `Edit`, no `Write`, no `Bash`. Without a `tools` line it would
  get the tools of the main session.
- `model: inherit` uses the model of the main session. A cheaper model
  for simple tasks is possible here.

The checklist is the list of problems from
[the Part 6 project](project-05-snipbox-audit.html). A reviewer that
knows the project's history finds its old mistakes again when they come
back, which they do.

To use it, ask for it by name. Prompt 4 in `exercises/33/prompts.txt`:

```text
Use the security-reviewer subagent to review the changes on this branch
compared with main. Then show me its findings unchanged, and below them
your own assessment of each one.
```

"Unchanged" matters: otherwise the main session may summarise the
findings and drop the ones it disagrees with, and you never see them.

## Hooks

A hook is a shell command that Claude Code runs on an event. The events
include `PreToolUse` (before a tool runs, and able to block it),
`PostToolUse` (after a tool succeeded), `UserPromptSubmit`,
`SessionStart` and `Stop`, among others; `/hooks` shows what is
configured.

Hooks are configured in settings files, with the same levels as
permissions in [Chapter 14](14-permissions-and-settings.html). The
`hooks` part of `dot-claude/settings.json`:

```json
  "hooks": {
    "PreToolUse": [
      {
        "matcher": "Read",
        "hooks": [
          {
            "type": "command",
            "command": "\"$CLAUDE_PROJECT_DIR\"/.claude/hooks/block-env.sh"
          }
        ]
      }
    ],
    "PostToolUse": [
      {
        "matcher": "Edit|Write",
        "hooks": [
          {
            "type": "command",
            "command": "\"$CLAUDE_PROJECT_DIR\"/.claude/hooks/gofmt.sh"
          }
        ]
      }
    ]
  }
```

`matcher` selects the tool by name; `Edit|Write` matches either. The
command gets a JSON description of the event on standard input: the tool
name, its input (for file tools, `tool_input.file_path`), the session ID
and more. What the script does with its exit code:

- **0**: success. Claude Code continues.
- **2**: a blocking error. For `PreToolUse` the tool call is blocked. The
  text on standard error is given to Claude as the reason.
- **anything else**: a non-blocking error. Claude Code continues.

### gofmt after every edit

`dot-claude/hooks/gofmt.sh`:

```bash
#!/usr/bin/env bash
# PostToolUse hook: run gofmt on a .go file that Claude has just written
# or edited. Reads the hook JSON on stdin. Needs jq.
set -euo pipefail

file="$(jq -r '.tool_input.file_path // empty')"
case "$file" in
*.go) ;;
*) exit 0 ;;
esac
[ -f "$file" ] || exit 0

if ! out="$(gofmt -l -w "$file" 2>&1)"; then
	# Exit code 2: the message on stderr goes back to Claude.
	echo "gofmt failed on $file: $out" >&2
	exit 2
fi
exit 0
```

A hook is a program, so test it like one, without Claude: write the
JSON it receives into a file and pipe it in. `exercises/33/edit-sample.json`:

```json
{"session_id":"abc123","hook_event_name":"PostToolUse","tool_name":"Edit","tool_input":{"file_path":"ugly.go"}}
```

Claude Code sends an absolute path; a relative one works the same for a
test. With a badly formatted `ugly.go`:

```bash
cat ugly.go
.claude/hooks/gofmt.sh < edit-sample.json; echo "exit=$?"
cat ugly.go
```

Output:

    package main
    func  main( ) {
    println( "hi" )
    }
    exit=0
    package main

    func main() {
    	println("hi")
    }

With a syntax error in the file:

    gofmt failed on ugly.go: ugly.go:3:15: expected '}', found 'EOF'
    exit=2

Claude gets that message right after its edit and can fix the file. The
CI formatting check of [Chapter 32](32-claude-on-github.html) no longer
fails on Claude's edits.

### Blocking reads of .env

[Chapter 14](14-permissions-and-settings.html) denied reading `.env`
with permission rules. A hook can do the same and also leave a record.
Snipbox logs its security events ([Chapter 29](29-logging-security-events.html));
an attempt to read the secrets file is a security event of the
development setup, and is worth a log line too.
`dot-claude/hooks/block-env.sh` (the part after `set -euo pipefail`):

```bash
input="$(cat)"
file="$(jq -r '.tool_input.file_path // empty' <<<"$input")"
name="$(basename -- "$file")"

case "$name" in
.env | .env.* | dot-env) ;;
*) exit 0 ;;
esac

log="${CLAUDE_PROJECT_DIR:-.}/.claude/security-events.log"
jq -cn --arg time "$(date -u +%Y-%m-%dT%H:%M:%SZ)" \
	--arg event "env_read_blocked" \
	--arg file "$file" \
	--arg session "$(jq -r '.session_id // empty' <<<"$input")" \
	'{time: $time, event: $event, file: $file, session: $session}' >>"$log"

# Exit code 2 blocks the tool call; stderr tells Claude why.
echo "Reading $name is not allowed in this project. Ask the user for the value you need." >&2
exit 2
```

Tested with `exercises/33/read-env-sample.json` and
`read-main-sample.json`:

```bash
.claude/hooks/block-env.sh < read-env-sample.json; echo "exit=$?"
.claude/hooks/block-env.sh < read-main-sample.json; echo "exit=$?"
cat .claude/security-events.log
```

Output:

    Reading .env is not allowed in this project. Ask the user for the value you need.
    exit=2
    exit=0
    {"time":"2026-12-16T05:14:29Z","event":"env_read_blocked","file":".env","session":"abc123"}

Add `.claude/security-events.log` to `.gitignore`.

This hook covers the Read tool only. `cat .env` through the Bash tool is
a different tool call. Keep the deny rules of
[Chapter 14](14-permissions-and-settings.html), and use the sandbox for
shell commands: a hook is one layer, not the whole defence.

::: warn
A hook runs with your user's rights, every time its event happens,
without asking. A hook in a repository you cloned runs code written by
someone else on your machine. Read `.claude/settings.json` and every
script it names before you start Claude Code in a repository you did not
write.
:::

::: try-this
Copy `gofmt.sh` and `edit-sample.json` into a scratch folder, create a
badly formatted `ugly.go`, and run the test above. Then break the
`jq` line (a typo in the field name) and run it again. What happens, and
would Claude notice?
:::

## MCP servers

The Model Context Protocol (MCP) is a standard way to give an agent new
tools. An MCP server is a program, local or remote, that offers tools:
"search the issue tracker", "query this database", "read this design
file". Claude Code connects to it and Claude can call its tools like its
own.

Add one with `claude mcp add`:

```bash
claude mcp add --transport http tracker https://mcp.tracker.example.com/mcp
claude mcp add --transport stdio localdb -- <command that starts the server>
claude mcp list
```

`--transport http` is for a remote server, `stdio` for a local program
that Claude Code starts. The scope decides who gets it:

| Scope | Flag | Stored in | For |
|---|---|---|---|
| local (default) | `--scope local` | `~/.claude.json`, for this project | You, in this project |
| project | `--scope project` | `.mcp.json` in the repository | Everyone who clones it |
| user | `--scope user` | `~/.claude.json` | You, in all projects |

A project `.mcp.json`:

```json
{
  "mcpServers": {
    "tracker": {
      "type": "http",
      "url": "https://mcp.tracker.example.com/mcp",
      "headers": {
        "Authorization": "Bearer ${TRACKER_TOKEN}"
      }
    }
  }
}
```

`${TRACKER_TOKEN}` is taken from the environment when Claude Code
starts, so the token itself is never in the repository. When a session
starts in a project with an `.mcp.json`, Claude Code asks before it uses
those servers. `/mcp` shows the servers, their status, and handles
logins for servers that use OAuth.

Snipbox does not need an MCP server; its data is a local SQLite file
that the `sqlite3` command can read. Add a server when Claude needs a
system it cannot reach with the commands it already has, and be as
careful with it as with any dependency:

- An MCP server runs with your rights (local) or with the rights of the
  token you give it (remote).
- Its tool results are input to Claude, like a web page. A server that
  returns text from issues or emails returns text that anyone could have
  written, and that text can contain instructions.
- Every server's tool descriptions take up context in every session.
  Remove the ones you do not use.

## Plugins

A plugin bundles skills, subagents, hooks and MCP servers so they can be
installed together, from a marketplace or a Git repository. `/plugin`
opens the plugin manager; `claude plugin` does the same from the shell.
Anthropic runs an official marketplace, and anyone can publish their own.

Everything said above applies to a plugin, at once: its hooks run on
your machine, its MCP servers get your data, its skills put instructions
into your sessions. Read a plugin before installing it, as you would read
a script before piping it into `bash`. `claude plugin disable` turns one
off.

## Every extension runs with your permissions

Summed up, the rule for all four: an extension is code or instructions
that act as you. A skill can tell Claude to run commands; a subagent with
`Bash` can run them; a hook runs them itself; an MCP server is a program
you started. None of them get rights you do not have, and all of them get
the rights you do have.

For a project:

- Commit `.claude/` and `.mcp.json` and review changes to them like
  changes to code. A pull request that edits a hook is a pull request
  that runs code on every developer's machine.
- Keep secrets out of all of them; use environment variables.
- Prefer the smallest tool set: a read-only subagent, a hook that does
  one thing, a skill that reports and does not change files.

## More on this chapter

One page goes deeper, with more examples and homework:

- [33a Hooks in detail](33a-hooks-in-detail.html)

## Homework

Homework files are in `exercises/33/homework/`.

::: homework
### Problem 1 — A go vet hook

Finish `exercises/33/homework/01-govet-hook.sh`: after an edit of a
`.go` file, run `go vet` on its package and, if it reports a problem,
give the report to Claude. Test it with
`exercises/33/edit-sample.json`, once with a file that `go vet`
complains about and once with a clean file.

### Problem 2 — Fix a subagent

`exercises/33/homework/02-test-writer.md` is meant to be a read-only
reviewer of tests. List what is wrong with it and write a corrected
version.

### Problem 3 — A project MCP configuration

`exercises/33/homework/03-mcp.json` is about to be committed. What is
wrong with it? Fix it.

### Challenge — A changelog skill

Write a skill `/changelog-entry` that drafts the changelog entry for the
commits since the last tag, as prompt 1 of
[Chapter 31](31-versions-and-releases.html) does, and changes no file.
Decide which front matter settings it needs and explain each one.
:::

Stuck or finished? Open the
[homework solutions page](33-extending-claude-code-solutions.html).
