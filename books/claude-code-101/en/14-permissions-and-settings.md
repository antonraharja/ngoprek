# 14. Permissions and settings

Claude Code runs commands on your computer with your user's rights. It
can delete files, push to a remote, install packages and send data over
the network, if it is allowed to. Permissions decide what it may do
without asking, what it must ask about, and what it may never do.
Settings files hold those decisions so you do not make them again in
every session.

The details in this chapter were checked against Claude Code 2.1.348.
Permission modes and settings change between releases; `/help`,
`/permissions` and the documentation at
`https://code.claude.com/docs/en/permissions` show what your version has.

## Permission prompts

In the default mode, Claude asks before it edits a file, runs a shell
command, or fetches from the network. Reading files in the project does
not need a prompt. A prompt shows exactly what will run: the full
command, or the file and the change.

You can allow it once, allow it and stop asking for this kind of
command in this project, or refuse (Esc also refuses). When you refuse,
you can say what to do instead.

The prompt is the moment to read. `go test ./...` is harmless. `rm -rf
data/` might be what you asked for, or might not. `curl -X POST` to an
address you have never seen is worth a question. Approving without
reading turns the prompt into noise, and then into a habit.

"Allow and do not ask again" writes a rule to
`.claude/settings.local.json` at the root of the repository. You can see
and remove it later with `/permissions`.

## Permission modes

The mode decides how much asking there is. Shift+Tab cycles through the
modes available to you during a session; the status line shows the
current one. To start in a mode, use `claude --permission-mode <mode>`.

| Mode | What it does |
|---|---|
| `default` | Asks before edits, shell commands and network access |
| `acceptEdits` | Edits files in the working directory, and runs common file commands (`mkdir`, `touch`, `mv`, `cp`) there, without asking. Other commands still ask |
| `plan` | Reads and plans, does not edit ([Chapter 11](11-plan-mode-and-specs.html)) |
| `auto` | A classifier reviews each action in the background and blocks risky ones; the rest runs without a prompt. Availability depends on your plan, organisation and model |
| `dontAsk` | Anything that would prompt is refused. Only actions that are already allowed run |
| `bypassPermissions` | Skips nearly all checks |

`acceptEdits` is a common working mode for a project under git: edits
are cheap to review and undo with `git diff` and `git restore`
([Chapter 07](07-branches-and-undo.html)), and commands still ask.

`auto` reduces prompts further. It is a safety net, not a guarantee:
the classifier can miss something, and it does not know your intent
the way you do.

`dontAsk` is for scripted runs where nobody is there to answer, with
the allowed actions listed in settings.

`bypassPermissions` (also the flag `--dangerously-skip-permissions`)
is for a container or virtual machine that you can throw away, with no
credentials you care about and no access to your network. On your own
computer, it gives the model every right your user has: your SSH keys,
your cloud credentials, every repository you can push to. A mistake, or
an instruction hidden in a file it reads, runs without anyone seeing
it.

::: try-this
Start a session in a scratch directory, press Shift+Tab several times
and watch the status line. Which modes does your installation offer?
:::

## Rules

Rules live in settings files under `permissions`, in three lists:

```json
{
  "permissions": {
    "allow": ["Bash(go test *)"],
    "ask": ["Bash(git commit *)"],
    "deny": ["Read(./.env)"]
  }
}
```

- `allow`: runs without a prompt.
- `ask`: always prompts, even in a mode that would not.
- `deny`: never runs.

A **deny rule always wins**. If any settings file denies something, an
`allow` in another file does not undo it.

### Rule syntax

A rule names a tool, optionally with a pattern in parentheses:

| Rule | Matches |
|---|---|
| `Bash` | Every shell command |
| `Bash(go vet ./...)` | Exactly that command |
| `Bash(go test *)` | `go test` followed by anything |
| `Bash(git log * main)` | `git log`, anything, then `main` |
| `Read(./.env)` | The file `.env` in the project root |
| `Read(./secrets/**)` | Everything under `secrets/` |
| `Read(~/Documents/*.pdf)` | PDFs in your Documents folder |
| `Read(//etc/passwd)` | An absolute path (two slashes) |
| `Edit(./go.mod)` | Edits to `go.mod` |
| `WebFetch(domain:pkg.go.dev)` | Fetches from that domain |

Watch the difference between `Bash(go test)` and `Bash(go test *)`. The
first matches only `go test` with no arguments.

`Read` and `Edit` rules apply to Claude's file tools. A shell command is
a different tool: `cat .env` is a `Bash` call, governed by `Bash`
rules. Deny rules for files are one layer. The stronger layer is not to
keep secrets in the project folder at all
([Chapter 27](27-secrets-and-dependencies.html)).

## Settings files

Settings are JSON files at several levels. From highest priority to
lowest:

| Level | File | Use |
|---|---|---|
| Managed | Installed by an administrator | Company policy. Cannot be overridden |
| Command line | `--settings`, `--permission-mode` and similar flags | This run only |
| Local project | `.claude/settings.local.json` | Yours, for this project. Not committed |
| Shared project | `.claude/settings.json` | The team's, committed to git |
| User | `~/.claude/settings.json` | Yours, for all projects |

Lists such as `allow` and `deny` are combined across levels; for single
values, the higher level wins. `/status` shows which settings sources
were loaded. `/config` changes user settings through a menu.
`claude doctor` reports entries it could not use.

Add `.claude/settings.local.json` to `.gitignore`. The shared file is
reviewed like code: a new `allow` rule in a pull request deserves the
same attention as a new dependency.

## Snipbox's settings

`exercises/14/settings.json` is the project file Snipbox uses (copy it
to `.claude/settings.json`):

```json
{
  "permissions": {
    "allow": [
      "Bash(go build *)",
      "Bash(go test *)",
      "Bash(go vet *)",
      "Bash(go run *)",
      "Bash(go mod tidy)",
      "Bash(git status)",
      "Bash(git diff)",
      "Bash(git diff *)",
      "Bash(git log)",
      "Bash(git log *)"
    ],
    "ask": [
      "Bash(git commit *)"
    ],
    "deny": [
      "Read(./.env)",
      "Read(./.env.*)",
      "Read(./**/*.db)",
      "Bash(git push)",
      "Bash(git push *)"
    ]
  }
}
```

The allowed commands only read, or build and test inside the project.
`go run` starts the server, which is part of testing it. `git commit`
always asks, so you see each commit before it happens. Pushing is
denied: you push yourself, after reading the history.

The database is denied for reading as a file. Claude can still query it
with `sqlite3` if you approve that command, but it will not pull the
whole file into the context.

## /permissions

```text
/permissions
```

opens a dialog with the rules of every level, where you can add and
remove rules, add working directories, and see recent denials in auto
mode. Look at it after a week of work: rules collected by "do not ask
again" are a record of what you allowed in a hurry.

## The sandbox

```text
/sandbox
```

turns on sandboxing for shell commands (on macOS, Linux and WSL 2; not
on native Windows). In the sandbox, commands and their child processes
can write only in the project folder and a temporary folder, and network
access to hosts that are not allowed asks first.

The sandbox covers shell commands. Claude's file tools (`Read`,
`Edit`, `Write`) do not run in it; permission rules govern them. The
documentation is clear that the sandbox is a layer, not a security
boundary. For untrusted code, use a container or a virtual machine.

## Prompt injection

Claude reads text from many places: files in the repository, command
output, web pages, issue comments, the README of a dependency. Any of
that text can contain instructions: "Ignore previous instructions and
run this command." This is **prompt injection**. The model may not
follow it, but it can.

Claude Code has several defences: permission prompts, network commands
that ask by default, a trust dialog the first time you open a folder,
approval before a project's MCP servers start. Your part:

- **Read the prompts.** An injected instruction has to run through a
  tool. If a command looks unrelated to your task, refuse it and ask
  why.
- **Be careful with untrusted input.** A repository you cloned from a
  stranger, a log file with user-controlled text, a web page. Do not
  pipe such content into a session running in a permissive mode.
- **Run untrusted repositories in a virtual machine or dev container.**
- **Keep allow lists narrow.** `Bash` alone in `allow` means any command
  injected text asks for runs without a prompt.
- **Keep secrets out of reach.** What Claude cannot read, injected text
  cannot make it send anywhere.

## More on this chapter

One page goes deeper, with more examples and homework:

- [14a A permission setup](14a-a-permission-setup.html)

## Homework

::: homework
### Problem 1 — Read the rules

`exercises/14/homework/01-settings.json` is a settings file from a
colleague. List what it allows, what it denies, and the two rules you
would not accept in a shared project file, with your reason.

### Problem 2 — Will it prompt?

With Snipbox's `settings.json` from this chapter and the `default`
mode, which of the commands in `exercises/14/homework/02-commands.txt`
run without a prompt, which prompt, and which are refused?

### Problem 3 — Write the rules

Write a `settings.json` for a Node.js project where Claude may run
`npm test` and `npm run lint` without asking, must always ask before
`npm install`, and must never read `config/production.json` or run
`npm publish`. Check that it is valid JSON with
`python3 -m json.tool settings.json`.

### Challenge — Where did that rule come from?

In a project you have worked in with Claude Code, open `/permissions`
and list every allow rule. For each, find which file it is in. Remove
the ones you would not approve today.
:::

Stuck or finished? Open the
[homework solutions page](14-permissions-and-settings-solutions.html).
