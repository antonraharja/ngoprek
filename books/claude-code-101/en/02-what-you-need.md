# 02. What you need

This chapter lists what you need before Chapter 3 installs Claude Code:
an account, a supported computer, and the tools the rest of the book
uses. At the end is a checklist. If you already have a terminal, Git and
Go installed, read the account section and the checklist, and move on.

## An account

Claude Code needs one of these:

- **A Claude subscription** that includes Claude Code: Pro, Max, Ultra,
  Team or Enterprise. You log in with the same account you use on
  claude.ai. The free claude.ai plan does not include Claude Code.
- **A Claude Console account** (the API platform), billed per token.
- **A cloud provider account** with access to Claude models: Amazon
  Bedrock, Google Cloud, or Microsoft Foundry. Your organisation sets
  this up; it is not covered in this book.

Which plans exist, and what they cost, changes. This book does not give
prices. See the pricing page on claude.com before you choose.

### Usage limits and per-token billing

The two common ways of paying behave differently, and it helps to know
which one you are on before a long session.

| | Subscription (Pro, Max, ...) | Console (API) |
|---|---|---|
| You pay | A fixed amount per month | For each token sent to and from the model |
| The limit | Usage limits per time window; when you reach one, you wait or buy extra usage | A spending limit you set in the Console |
| Good for | Daily use by one person | Automation, CI, organisations that budget per token |

A **token** is a piece of text, roughly a short word or part of a long
one. Everything Claude reads counts: your prompt, the files it opens, the
output of the commands it runs, and the conversation so far. Its replies
and the code it writes count too. A session that reads a large log file
uses many tokens even if your prompt was one line.

Inside a session, `/usage` shows what the session has used and, on a
subscription, how close you are to your plan's limits. (`/cost` is
another name for the same command.) On a subscription, the cost shown is
an estimate at list prices, not your bill. Chapter 13 shows how to keep
sessions small.

::: note
If you use Claude Code at work, ask first which account to use. Many
companies have a Team or Enterprise plan, with settings managed by an
administrator, and do not allow personal accounts for company code.
:::

## A supported computer

Claude Code runs on:

| System | Versions |
|---|---|
| macOS | 13.0 or later |
| Windows | Windows 10 version 1809 or later, Windows Server 2019 or later |
| Linux | Ubuntu 20.04+, Debian 10+, Alpine Linux 3.19+ |

It needs at least 4 GB of memory, an x64 or ARM64 processor, and an
internet connection: the model runs on Anthropic's servers, not on your
computer. Node.js is not needed for the standard installer.

### Windows: native or WSL

On Windows you have two choices:

- **Native Windows.** Claude Code runs in PowerShell or CMD. Install
  [Git for Windows](https://git-scm.com/downloads/win) too: it brings Git
  Bash, which Claude Code uses to run shell commands. Without it, Claude
  Code runs commands through PowerShell instead.
- **WSL 2** (Windows Subsystem for Linux). You get a real Linux system
  inside Windows, and install Claude Code inside it as on Linux. This is
  also the only Windows option that supports Claude Code's sandbox
  (Chapter 14).

This book shows commands for a Bash shell. On macOS, Linux and WSL that
is the normal terminal. On native Windows, use Git Bash for the commands
in this book, or translate them to PowerShell. Where Windows differs in
a way that matters, the text says so.

## A terminal and a shell

You need to be comfortable with:

- moving between folders (`cd`, `ls` or `dir`, `pwd`),
- running a program and reading what it prints,
- setting an environment variable for one command or one session,
- stopping a program with Ctrl+C.

Claude Code itself runs in the terminal. You type prompts into it, and
it shows you the commands it wants to run. Any terminal works: Terminal
or iTerm2 on macOS, Windows Terminal on Windows, the terminal of your
Linux desktop, or the terminal panel of your editor.

## Git

Part 2 is about Git and GitHub, and every later part uses them. Install
Git and check the version:

```bash
git --version
```

    git version 2.53.0

Your version number will differ. Any recent version is fine. If the
command is not found:

- **macOS:** run `xcode-select --install`, or install Git with Homebrew
  (`brew install git`).
- **Linux:** use the package manager, for example `sudo apt install git`.
- **Windows:** install Git for Windows (see above). In WSL, use `sudo apt
  install git` inside WSL.

## An editor

You read every change Claude makes, so you need an editor that is good
at showing code and diffs. Use the one you already know. VS Code and the
JetBrains IDEs have Claude Code integrations (Chapter 1), but the book
does not require them: everything works with the terminal and any
editor.

## Go

Snipbox, the app built from Part 4 on, is written in Go. Its `go.mod`
file says `go 1.26.0`, so you need **Go 1.26 or later**. Install it from
[go.dev/dl](https://go.dev/dl/) or with your package manager, then check:

```bash
go version
```

    go version go1.26.8 linux/amd64

Your version and platform will differ. If your package manager has an
older Go, use the installer from go.dev instead.

You do not need to be a Go expert. The code is explained where it
matters. If you have never written Go, [Go 101](../../go-101/en/index.html)
on this site covers the language from the start.

The Snipbox database is SQLite. The Go driver the book uses is written in
pure Go, so there is no C compiler to install. The `sqlite3` command-line
program is optional, but useful for looking inside the database in
Chapters 24 and 25:

```bash
sqlite3 --version
```

If it is missing: `brew install sqlite` on macOS, `sudo apt install
sqlite3` on Debian and Ubuntu, or the "command-line tools" download from
[sqlite.org](https://sqlite.org/download.html) on Windows.

## A GitHub account

Part 2 creates a repository on GitHub, and Part 7 runs Claude in GitHub
Actions. If you do not have an account, create one at
[github.com](https://github.com). A free account is enough. Chapter 8
installs the GitHub command-line tool `gh`; you do not need it yet.

If your company uses GitLab or another Git host, you can still follow
the book. The Git commands are the same. The GitHub-specific parts
(`gh`, Actions) have equivalents that the book does not cover.

## What you do not need

- **A powerful computer.** The model runs remotely. Your computer runs
  the terminal, Git and the Go compiler.
- **Prior experience with AI tools.** Chapter 3 starts from installing.
- **An API key** if you have a subscription. You log in through the
  browser.
- **Docker, a cloud account, or a server** for Parts 1 to 6. Chapter 30
  shows how to deploy, and what you need for it.

## A folder for the book

Pick a folder for your work, for example `code` in your home folder.
Each project in this book gets its own subfolder, and Claude Code is
always started inside the project's folder, never in your home folder.
Chapter 4 explains why: Claude Code works on the folder it was started
in, and you do not want it looking through everything you own.

The example files of this book (the exercises and projects linked from
each chapter) can be browsed on this site or downloaded as one zip file
from the [book's home page](../index.html).

## Checklist

Work through this list before Chapter 3. Each line is something you can
check with a command or by looking.

- [ ] I have a Claude account that includes Claude Code, or a Console
      account, and I know which one I will use.
- [ ] My system is in the table above. On Windows I have decided between
      native Windows (with Git for Windows) and WSL 2.
- [ ] I can open a terminal and run `cd`, `ls` (or `dir`) and `pwd`.
- [ ] `git --version` prints a version.
- [ ] `go version` prints 1.26 or later.
- [ ] (Optional) `sqlite3 --version` prints a version.
- [ ] I have an editor I am comfortable reading code in.
- [ ] I have a GitHub account, or I will make one before Chapter 8.
- [ ] I have a folder for the projects of this book.

When every required line is checked, continue with
[Chapter 3](03-install-and-first-session.html).
