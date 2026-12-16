# 03. Installing and the first session

This chapter installs Claude Code, logs in, and runs a first session in
an empty folder: Claude writes a small Go program, asks for permission
to create files and run a command, and you check the result. At the end
you know how to start, leave, and continue a session, and how to ask a
single question from the shell without starting one.

## About the examples in this book

Claude's replies are not the same twice. The same prompt in the same
folder gives a different wording, a different order of steps, and
sometimes different code. **The replies shown in this book are shortened
examples**, written to show the kind of answer to expect. Do not expect
your screen to match them word for word.

What *is* reproducible: the output of `git`, `go`, `curl` and the other
programs. Those outputs in the book come from real runs.

Claude Code changes often. This book was checked with **Claude Code
2.1.348, in December 2026**. If a command or a menu in your version
looks different, `/help` inside a session lists the commands your
version has, and the documentation at
[code.claude.com/docs](https://code.claude.com/docs/en/overview) is
current.

## Install

There are several ways to install Claude Code. The **native installer**
is the recommended one: it needs no Node.js, and it updates itself in
the background.

**macOS, Linux and WSL:**

```bash
curl -fsSL https://claude.ai/install.sh | bash
```

**Windows, in PowerShell:**

```powershell
irm https://claude.ai/install.ps1 | iex
```

**Windows, in CMD:**

```bat
curl -fsSL https://claude.ai/install.cmd -o install.cmd && install.cmd && del install.cmd
```

Each of these downloads a script and runs it. That is a common way to
install developer tools, and it is also a pattern you should not follow
blindly. If you want to see what the script does first, download it,
read it, then run it:

```bash
curl -fsSL https://claude.ai/install.sh -o install.sh
less install.sh
bash install.sh
```

### Package managers

If you prefer to manage software with a package manager:

| Package manager | Command | Updates |
|---|---|---|
| Homebrew (macOS, Linux) | `brew install --cask claude-code` | `brew upgrade claude-code` |
| WinGet (Windows) | `winget install Anthropic.ClaudeCode` | `winget upgrade Anthropic.ClaudeCode` |
| npm (needs Node.js 18+) | `npm install -g @anthropic-ai/claude-code@latest` | the same command again |

Installs through a package manager do **not** update themselves; you
run the update command. Do not use `sudo` with the npm install. There
are also apt, dnf and apk repositories for Linux; see the setup page of
the documentation.

### Check the install

Open a new terminal, so it picks up the new program, and run:

```bash
claude --version
```

    2.1.348 (Claude Code)

If the command is not found, the folder the installer used is not on
your `PATH`. The installer prints that folder at the end; add it to
`PATH` in your shell's startup file, then open a new terminal.

For a fuller check, run:

```bash
claude doctor
```

`claude doctor` checks the installation and the configuration and
reports problems, without starting a session. Run it whenever something
seems wrong with Claude Code itself (as opposed to with your code).

A native install updates itself. To update right now:

```bash
claude update
```

## Log in

Run `claude` in any folder for the first login. Claude Code opens a
browser page where you log in with your Claude account, or with your
Console account if you use API billing. Afterwards the terminal shows
that you are logged in, and you can close the browser tab.

The credentials are stored on your computer: in the Keychain on macOS,
in a file only your user can read on Linux, and in a file in your
profile on Windows. You do not log in again for each session.

Commands to manage the login from the shell:

```bash
claude auth status    # which account is logged in
claude auth logout
claude auth login
```

Inside a session, `/login` and `/logout` do the same.

::: warn
If the environment variable `ANTHROPIC_API_KEY` is set in your shell,
Claude Code offers to use that key, and usage is billed to the Console
account it belongs to, not to your subscription. If you have a
subscription and an old API key in your shell profile, remove the key
or decline when Claude Code asks.
:::

## The first session

Make an empty folder and start Claude Code inside it:

```bash
mkdir -p ~/code/hello
cd ~/code/hello
claude
```

### Workspace trust

The first time you start Claude Code in a folder, it asks whether you
trust the files in it. This matters because a project can contain
configuration that makes Claude Code run commands, and files whose text
tries to give Claude instructions. For a folder you just created, trust
it. For a repository you cloned from a stranger, read Chapter 14 first.

### The screen

After that you see a prompt where you type. Above it, Claude Code shows
the folder it works in. Below it, a status line shows the current mode
and other information. You type a request in plain language and press
Enter.

Type this prompt (it is also in `exercises/03/prompts.txt`):

```text
Create a Go module named example.com/hello in this folder, with a main.go
that prints today's date as YYYY-MM-DD and the number of days left in the
current year. Standard library only. Then run it with go run and show me
the output.
```

To type several lines in one prompt, press Ctrl+J for a new line (in
many terminals Shift+Enter works too). Enter sends the prompt.

### Permission prompts

Claude now works through the loop from Chapter 1. It looks at the folder
(it is empty), decides on two files, and wants to create them. Before it
writes a file, Claude Code shows you what it wants to write and asks for
permission. The exact wording of the choices depends on the version, but
they amount to:

- **Yes**: allow this one action.
- **Yes, and don't ask again** for this kind of action in this
  project: Claude Code remembers the choice.
- **No**, optionally with a note telling Claude what to do instead.

For now, answer **Yes** each time, and read what you approve. Then it
wants to run `go run .`: a shell command, which also needs your
permission. Approve it too.

When it is done, you see something like this. This is a shortened
example; your wording will differ:

> I created `go.mod` and `main.go`. Running it:
>
>     Today is 2026-12-16
>     Days left this year: 15
>
> The program computes the day of the year of December 31 and subtracts
> today's day of the year.

The file Claude wrote will not be identical to the one in
`exercises/03/hello/main.go`, but it should do the same thing.
Check it yourself in a second terminal:

```bash
cd ~/code/hello
go run .
```

    Today is 2026-12-16
    Days left this year: 15

Your date and count will be different. This step is not a formality.
The point of the whole book is that you check. Here the check is to run
the program yourself and read `main.go`. Does it do what the prompt
asked? Is there anything in it you do not understand?

::: try-this
Ask a follow-up in the same session:

```text
Explain the line that computes the number of days. Could it be off by one
on December 31? Do not change the code.
```

"Do not change the code" makes this a question, not a task. Claude
answers without editing anything. Compare its answer with what you
think, then try the program with a faked date if you want to be sure.
:::

### Useful commands inside a session

Lines that start with `/` are commands for Claude Code itself, not
prompts for the model:

| Command | What it does |
|---|---|
| `/help` | Lists the commands available in your version |
| `/exit` | Ends the session (Ctrl+D twice does the same) |
| `/clear` | Starts a new, empty conversation in the same session |
| `/usage` | Shows what the session has used, and your plan's limits |
| `/model` | Shows or changes the model |

Type `/` alone to see a list you can filter by typing.

Press **Esc** while Claude is working to interrupt it. The work it has
already done stays; you can then type a correction. Chapter 4 covers
this and more.

## Leaving and coming back

End the session with `/exit`. The conversation is saved on your
computer. Back in the shell, there are two ways to return to it:

```bash
claude -c          # continue the most recent conversation in this folder
claude -r          # pick an earlier conversation from a list
```

`claude -c` (long form `--continue`) is the one you use most: you closed
the terminal, or went to lunch, and want to pick up where you stopped.
`claude -r` (`--resume`) shows a list of earlier conversations to pick
from. Inside a session, `/resume` does the same.

Continuing a conversation brings back what was said, not a memory of
your project in general. A new session starts without any knowledge of
the last one, apart from what is written in files such as `CLAUDE.md`
(Chapter 12).

## One question without a session

Sometimes you do not want a conversation, just one answer. **Print
mode** sends one prompt, prints the answer, and exits:

```bash
claude -p "In two sentences: what does main.go in this folder print?"
```

The `-p` (`--print`) flag makes Claude Code work like any other
command-line program. You can pipe text into it:

```bash
go vet ./... 2>&1 | claude -p "Explain these warnings, one line each."
```

and pipe its answer into another program. Part 7 uses print mode in
scripts and CI. For the interactive work in most of this book, you use
plain `claude`.

::: note
Print mode does not stop to ask you for permission the way an
interactive session does. Use it for questions and reading. For changes,
use an interactive session, where you see and approve each step.
:::

## What can go wrong

| Symptom | Likely cause |
|---|---|
| `claude: command not found` | New terminal needed, or the install folder is not on `PATH` |
| The browser does not open for login | Copy the URL that the terminal prints into a browser yourself |
| Usage is billed to the Console, not the subscription | `ANTHROPIC_API_KEY` is set in your shell |
| On Windows, commands fail with Bash syntax errors | Git for Windows is not installed, so commands run in PowerShell |
| Something odd about Claude Code itself | Run `claude doctor` |

## Homework

Starters and answers are in `exercises/03/homework/`.

::: homework
### Problem 1 — Your installation

Run `claude --version` and `claude doctor`. Write down the version, how
you installed Claude Code, and whether it updates itself. If `doctor`
reported a problem, write down what it was and how you fixed it.

### Problem 2 — A second program

Make a new empty folder `reverse`, start Claude Code in it, and ask for
a Go program that reads lines from standard input and prints them in
reverse order. Write the prompt yourself. Then check the program from
your own terminal with:

```bash
printf 'one\ntwo\nthree\n' | go run .
```

What happens with empty input? Read the code and decide whether it
handles a read error.

### Problem 3 — Print mode

In the `hello` folder, ask with `claude -p` what the program prints.
Then pipe the output of `go run .` into `claude -p` and ask whether the
number of days is right for today's date. Write down one difference
between print mode and an interactive session.

### Problem 4 — Continue or resume

Start a session in `hello`, ask one question, and `/exit`. Then run
`claude -c` and ask: "What did I ask you in this conversation?" Exit
again and run `claude -r`. Explain in one sentence each when you would
use `-c` and when `-r`.

### Challenge — Read before you run

Download the install script to a file instead of piping it into `bash`,
and read it. Write down three things it does (for example: where it
puts the program, what it checks first, what it downloads).
:::

Stuck or finished? Open the
[homework solutions page](03-install-and-first-session-solutions.html).
