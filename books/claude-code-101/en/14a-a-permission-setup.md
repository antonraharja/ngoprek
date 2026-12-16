# 14a. A permission setup

[Chapter 14](14-permissions-and-settings.html) gave Snipbox a short
settings file: some commands allowed, `git commit` asked, `.env` and
`git push` denied. This page takes that file apart and builds a better
one, rule by rule, with the reason for each line. On the way it covers
the details that decide whether a rule does what you think: the order in
which rules are checked, how a command with `&&` or `|` is matched, what
the path in a `Read` rule is relative to, what auto mode does with your
rules, and the sandbox settings.

The details were checked against Claude Code 2.1.348 and the
documentation at `https://code.claude.com/docs/en/permissions`. The files
are in `exercises/14/practice/`.

## The order: deny, then ask, then allow

When Claude wants to use a tool, Claude Code checks the rules in a fixed
order: **deny first, then ask, then allow**. The first list with a
matching rule decides. How specific a rule is does not change the order.

That has two consequences that surprise people.

A broad deny beats a narrow allow:

```json
{
  "permissions": {
    "allow": ["Bash(git push origin feature-*)"],
    "deny": ["Bash(git push *)"]
  }
}
```

`git push origin feature-search` matches both rules. The deny list is
checked first, so the push is refused. There is no way to write an
exception into `allow`; narrow the deny rule instead.

A matching ask prompts even when a more specific allow matches:

```json
{
  "permissions": {
    "allow": ["Bash(git commit -m *)"],
    "ask": ["Bash(git commit *)"]
  }
}
```

`git commit -m "Fix search"` prompts. For Snipbox that is what we want:
every commit is shown before it happens.

The lists of all settings files are combined before this check. A deny
in your user settings (`~/.claude/settings.json`) blocks an allow in a
project's `.claude/settings.json`. That is useful: one line in your user
file, such as `"Bash(git push --force *)"`, protects every project you
open, whatever its own settings say.

## Commands with && and |

A shell command is often several commands joined together. Claude Code
splits a compound command before matching: on `&&`, `;` and `|`, and
into subshells, command substitutions and loop bodies. A **deny or ask
rule applies when any part matches**.

| Command | Rules | Result |
|---|---|---|
| `go test ./... && git push` | allow `Bash(go test *)`, deny `Bash(git push)` | Refused: one part is denied |
| `cd /tmp && git clean -fdx` | ask `Bash(git clean *)` | Prompts: one part asks |
| `go test ./... && git commit -m x` | allow `Bash(go test *)`, ask `Bash(git commit *)` | Prompts |

So an allowed command cannot carry a denied one past the rules by being
first in the line.

The splitting has a limit that matters more. Rules **match the text of
the command, not the program that runs**. The documentation gives the
example: `Bash(curl *)` does not match `/usr/bin/curl ...`, and it does
not match `sh -c 'curl ...'`. In the same way, with Snipbox's rules:

| Command | Deny rule | Matches? |
|---|---|---|
| `git push origin main` | `Bash(git push *)` | Yes |
| `/usr/bin/git push origin main` | `Bash(git push *)` | No |
| `rm -rf tmp` | `Bash(rm -rf *)` | Yes |
| `rm -fr tmp` | `Bash(rm -rf *)` | No |

A command that no rule matches falls back to the mode. In the default
mode it prompts, so you still see it. In a mode that runs commands
without asking, it runs. A deny rule is a guard against the commands
Claude usually types; it is not a security boundary around a program.
The boundary for shell commands is the sandbox, later on this page.

One syntax note: a rule like `Bash(command:rm *)` is an older form. It
is ignored with a warning. Write `Bash(rm *)`.

## Paths in Read and Edit rules

`Read` and `Edit` rules use the pattern syntax of `.gitignore`. The start
of the pattern decides what it is relative to:

| Pattern | Relative to | Example |
|---|---|---|
| `//path` | The root of the file system | `Read(//etc/ssl/private/**)` |
| `~/path` | Your home directory | `Read(~/.aws/**)` |
| `/path` | The settings file's source: for project settings, the project root | `Edit(/.github/**)` |
| `./path` or `path` | The current directory | `Read(./secrets/**)` |
| a bare name | Matches at any depth | `Read(.env)`, the same as `Read(**/.env)` |

Inside a pattern, `*` matches within one path segment and `**` matches
across directories. A pattern that starts with `!` is a negation: it
takes files back out of the earlier patterns.

Two of these matter for a shared project file:

- **`/` versus `./`.** In `.claude/settings.json`, `Edit(/go.mod)` always
  means the `go.mod` at the project root. `Edit(./go.mod)` means the
  `go.mod` in the directory Claude was started in, which is not the
  root if someone starts Claude in `deploy/`. For paths from the project
  root, use `/`.
- **Bare names.** `Read(.env)` covers `.env` in every folder of the
  project, also `config/.env` that someone adds next year. Chapter 14
  wrote `Read(./.env)`, which covers only one place.

With a negation, the deny rules for environment files become:

```json
"deny": [
  "Read(.env)",
  "Read(.env.*)",
  "Read(!.env.example)"
]
```

`.env`, `.env.local` and `.env.production` are refused anywhere in the
project; `.env.example`, which holds no secrets and documents the
variables ([Chapter 27](27-secrets-and-dependencies.html)), can be read.

On macOS and Linux, a deny rule also applies to the real location of a
file behind a symbolic link, so a link named `notes.txt` that points at
`.env` does not get around `Read(.env)`.

## What a Read rule covers

A `Read` deny applies to Claude's `Read` tool, to its search tools `Grep`
and `Glob` (the documentation calls this best effort), and to files you
mention with `@`. A rule named after a search tool, such as
`Grep(docs/**)`, does not restrict searching; write `Read(docs/**)`.

Shell commands are another tool. `cat .env` is a `Bash` call and is
governed by `Bash` rules and by the sandbox, not by the `Read` rules.
So the `Read` rules keep secrets out of the common path, and three other
things keep them out of reach: keeping real secrets out of the project
folder, a narrow `allow` list so an unusual shell command prompts, and
the sandbox.

## More folders

Snipbox sometimes needs a file from outside its folder, for example the
design notes in a sibling folder. There are two ways to give access:

- `permissions.additionalDirectories` in a settings file gives file
  access to the folders listed, and nothing more.
- `--add-dir <folder>` on the command line, or `/add-dir` in a session,
  gives access and also loads that folder's `CLAUDE.md`, rules and
  skills.

Entries in a project's settings file take effect only after you have
trusted the folder (the workspace trust prompt of
[Chapter 03](03-install-and-first-session.html)).

## The default mode in settings

`permissions.defaultMode` sets the mode a session starts in. Two limits:

- Project files (`.claude/settings.json` and `.claude/settings.local.json`)
  cannot set `auto` or `bypassPermissions`. A cloned repository cannot
  put you in a mode that runs commands without asking.
- `bypassPermissions` applies only when the session was started with it
  available (the flag, or `defaultMode` in your user settings, a
  `--settings` file or managed settings). Claude Code never saves it as
  `defaultMode` by itself.

The mode is a personal choice, so Snipbox's shared file does not set
one. If you like `acceptEdits`, put it in your
`.claude/settings.local.json`.

## Auto mode and your rules

In auto mode ([Chapter 14](14-permissions-and-settings.html)) a
classifier reviews actions in the background. The order of checks is:

1. Your allow, ask and deny rules, as above.
2. Read-only actions and edits to files in the working directory are
   approved without review (writes to protected paths are still
   reviewed).
3. Everything else goes to the classifier.

The classifier sees your messages, the `CLAUDE.md` content and the tool
calls. By default it allows, among other things, file operations in the
working directory, installing dependencies from a lock file or manifest,
read-only web requests, and pushing to a branch of the current
repository that is not named like a deployment target. It blocks by
default, among other things, `curl ... | bash`, sending sensitive data to
outside hosts, production deploys and migrations, force pushes,
`git reset --hard`, `terraform destroy`, and merging pull requests that
were not approved. `claude auto-mode defaults` prints the built-in rules
of your version.

Three details for Snipbox:

- **Your rules come first.** Auto mode would allow pushing to a feature
  branch; Snipbox's deny on `git push` still refuses it. Keep the deny
  rules for what you want to do yourself.
- **Broad allow rules are dropped.** When a session enters auto mode,
  allow rules such as `Bash(*)` stop applying; narrow ones like
  `Bash(go test *)` stay.
- **It falls back to asking.** After 3 blocked actions in a row, or 20
  in a session, auto mode pauses and prompts you again. A session that
  keeps hitting blocks is a session to read.

Settings for the classifier (`autoMode.environment` for infrastructure
you trust, `autoMode.allow` for exceptions) are described on the
documentation page for auto mode configuration.

## Sandbox settings

`/sandbox` turns the sandbox on for the project and writes the setting to
`.claude/settings.local.json`. The same keys can be written by hand. On
Linux and WSL 2 the sandbox needs `bubblewrap` and `socat`
(`sudo apt-get install bubblewrap socat` on Ubuntu); macOS needs nothing
extra; native Windows is not supported.

| Key | Meaning |
|---|---|
| `sandbox.enabled` | Run shell commands in the sandbox |
| `sandbox.autoAllowBashIfSandboxed` | Approve sandboxed commands without a prompt (the auto-allow mode of `/sandbox`) |
| `sandbox.filesystem.allowWrite` | More folders where commands may write; on Linux, create them first |
| `sandbox.network.allowedDomains` | Hosts commands may reach; `*.example.com` covers subdomains |
| `sandbox.network.strictAllowlist` | `true`: other hosts are refused without a prompt |
| `sandbox.credentials.files`, `sandbox.credentials.envVars` | Files and environment variables hidden from commands |
| `sandbox.excludedCommands` | Commands that run outside the sandbox, for example `docker compose *` |
| `sandbox.allowUnsandboxedCommands` | `false`: a command that fails in the sandbox is not retried outside it |
| `sandbox.failIfUnavailable` | `true`: refuse to start when the sandbox cannot run |

Go writes outside the project folder: the build cache and the module
cache. Their locations depend on the machine:

```bash
go env GOCACHE GOMODCACHE GOPROXY GOSUMDB
```

Output on the machine used for this book, with the home folder shown as
`/home/ana`:

    /home/ana/.cache/go-build
    /home/ana/go/pkg/mod
    https://proxy.golang.org,direct
    sum.golang.org

Those values go into the sandbox section. Because the paths belong to
one machine, the section goes in `.claude/settings.local.json`, not in
the shared file. `exercises/14/practice/14a-settings.local.json`:

```json
{
  "sandbox": {
    "enabled": true,
    "filesystem": {
      "allowWrite": [
        "/home/ana/.cache/go-build",
        "/home/ana/go/pkg/mod"
      ]
    },
    "network": {
      "allowedDomains": [
        "proxy.golang.org",
        "sum.golang.org"
      ],
      "strictAllowlist": true
    },
    "credentials": {
      "files": [
        { "path": "~/.netrc", "mode": "deny" }
      ],
      "envVars": [
        { "name": "GITHUB_TOKEN", "mode": "deny" }
      ]
    },
    "allowUnsandboxedCommands": false
  }
}
```

Go can download modules from the proxy and the checksum database, and
from nowhere else. A command cannot read `~/.netrc` or see
`GITHUB_TOKEN`. A command that fails in the sandbox is not run again
outside it. The documentation's own checks: `touch ~/sandbox-probe`
should fail (outside the allowed folders) and
`curl --noproxy '*' https://example.com` should be refused or ask.

## Managed settings

In a company, an administrator can install managed settings. They have
the highest priority and cannot be overridden by any other file or by
`--settings`. Some keys exist only for that level: for example
`allowManagedPermissionRulesOnly` (only the administrator's rules apply),
`disableBypassPermissionsMode` and `permissions.disableAutoMode`. If a
rule you wrote has no effect, `/status` shows whether managed settings
are loaded.

## Snipbox's permission file

`exercises/14/practice/14a-settings.json`, the shared
`.claude/settings.json`:

```json
{
  "permissions": {
    "allow": [
      "Bash(go build *)",
      "Bash(go test *)",
      "Bash(go vet *)",
      "Bash(go run *)",
      "Bash(go mod tidy)",
      "Bash(gofmt -l *)",
      "Bash(git status)",
      "Bash(git status *)",
      "Bash(git diff)",
      "Bash(git diff *)",
      "Bash(git log)",
      "Bash(git log *)",
      "Bash(git show *)"
    ],
    "ask": [
      "Bash(git commit *)",
      "Bash(git tag *)",
      "Bash(go get *)",
      "Bash(sqlite3 *)",
      "Edit(/.claude/**)",
      "Edit(/.github/**)",
      "Edit(/go.mod)"
    ],
    "deny": [
      "Read(.env)",
      "Read(.env.*)",
      "Read(!.env.example)",
      "Read(*.db)",
      "Read(*.db-*)",
      "Bash(git push)",
      "Bash(git push *)",
      "Bash(git reset --hard *)",
      "Bash(rm -rf *)"
    ]
  }
}
```

Line by line:

- **allow**: building, testing, vetting and running the app, tidying the
  module, listing unformatted files with `gofmt -l` (it changes
  nothing), and the git commands that only read. Each rule names the
  command and leaves the arguments open, so `go test -race -run TestHome
  ./...` is covered. There is no `Bash` on its own and no `git *`.
- **ask, commands**: a commit or tag is shown before it happens; a new
  dependency (`go get`) is a decision
  ([Chapter 27](27-secrets-and-dependencies.html)); `sqlite3` can change
  or delete data.
- **ask, edits**: Claude may edit the app freely in `acceptEdits` mode,
  but changes to its own settings and hooks (`/.claude/`), to CI
  (`/.github/`) and to the module file always prompt, even in that mode.
  The leading `/` ties each path to the project root.
- **deny, files**: environment files anywhere except the example, the
  database and its `-wal` and `-shm` files.
- **deny, commands**: pushing and `git reset --hard` are for you to do
  after reading the history; `rm -rf` is refused in its common form.
  Other spellings prompt, as the table above showed.

What to expect, from `exercises/14/practice/14a-tests.txt`:

| Action | Expected | Why |
|---|---|---|
| `go test ./...` | runs | allow |
| `go test ./... && git push` | refused | deny matches one part |
| `git commit -m "Add search"` | prompts | ask |
| `/usr/bin/git push origin main` | prompts | the text is not `git push` |
| `rm -fr tmp` | prompts | the text is not `rm -rf` |
| Read `config/.env` | refused | a bare name matches at any depth |
| Read `.env.example` | runs | the negation |
| Edit `store.go` in `acceptEdits` | runs | the mode |
| Edit `.claude/settings.json` in `acceptEdits` | prompts | ask on `/.claude/**` |

The outcomes follow from the documented rules; they were not recorded
from a session. Check them in yours: ask Claude to do each action, and
open `/permissions` to see which rule matched a denial.

::: try-this
Copy `14a-settings.json` to `.claude/settings.json` in a Snipbox
checkout, start a session in default mode and ask Claude to run
`go test ./... && git push`. Then ask for `/usr/bin/git push origin main`
and refuse the prompt. Which rule stopped the first, and why did the
second reach you as a prompt?
:::

## Homework

::: homework
### Problem 1 — Which rule decides

`exercises/14/homework/14a-01-order.txt` has six rule sets, each with an
action. Say whether the action runs, prompts or is refused in the
default mode, and which rule decides.

### Problem 2 — Paths

`exercises/14/homework/14a-02-paths.txt` has six `Read` rules and five
files. Which files does each rule match? Which answers change when
Claude starts in a subfolder?

### Problem 3 — Your sandbox

Write `.claude/settings.local.json` for Snipbox on your own machine:
the sandbox on, the Go caches from `go env` writable, only the Go proxy
and checksum database reachable, no retries outside the sandbox, and
`acceptEdits` as your default mode. Check it with
`python3 -m json.tool`.

### Challenge — Around rm -rf

List five commands that delete the folder `tmp` and do not match
`Bash(rm -rf *)`. Then say what actually protects Snipbox from an
unwanted delete, and in which order you would rely on those things.
:::

Stuck or finished? Open the
[homework solutions page](14a-a-permission-setup-solutions.html).
