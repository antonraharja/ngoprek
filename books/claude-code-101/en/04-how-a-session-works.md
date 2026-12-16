# 04. How a session works

Chapter 3 ran one prompt from start to finish. This chapter looks at
what happens inside a session: which tools Claude uses, when it asks for
permission, how to stop it, how to undo what it did, and how to give it
files, command output and pictures without retyping them. The practice
program is a small temperature converter in `exercises/04/temps/`.

Copy that folder somewhere outside this book's files, for example to
`~/code/temps`, and start Claude Code in it:

```bash
cp -r exercises/04/temps ~/code/temps
cd ~/code/temps
claude
```

The prompts used in this chapter are in `exercises/04/prompts.txt`.

## The working folder

Claude Code works on the folder you start it in, and the folders below
it. That is the **working folder** (or working directory). Claude can
read files there freely. Editing files there, and anything outside it,
needs permission.

This is why you start Claude Code inside a project, not in your home
folder. In your home folder, every file you own, including SSH keys and
browser profiles, is inside the working folder.

## Tools

Claude does not touch your computer directly. It asks Claude Code to
run a **tool**, and Claude Code runs it and gives the result back. The
tools fall into a few groups:

| Group | What it does | Example in the session |
|---|---|---|
| Read | Read a file, list a folder | Read main.go |
| Search | Find files by name, find text in files | Searched for "ParseFloat" |
| Edit and write | Change part of a file, create a file | Updated main.go |
| Shell | Run a command in your shell | Ran: go test ./... |
| Web | Search the web, fetch a page | Fetched pkg.go.dev/strconv |
| Agents | Start a helper (subagent) with its own context for a side task | Chapter 33 |

Each tool use is shown in the session as one line or a short block: the
tool, its target, and a summary of the result. You can expand it to see
the full output.

Ask a reading question first:

```text
Explain what this program does and how convert handles its input. Do not
change any files.
```

You will see it read `main.go` and probably `main_test.go`, with no
permission prompts: reading inside the working folder is allowed. Then
it answers. A shortened example:

> `temps` takes one argument such as `21.5C` or `70F`. `convert`
> uppercases it, takes the last character as the unit, and parses the
> rest with `strconv.ParseFloat`. C converts to F and F to C, with one
> decimal. Any other unit is an error. The test covers four conversions
> and one bad unit.

## Permission prompts and modes

Anything that changes something, or reaches outside, asks first. In the
standard mode that means:

- editing or creating a file,
- running a shell command (except some read-only ones),
- fetching from the network.

When a prompt appears, read it. For an edit you see the change as a
diff: lines removed and lines added. For a command you see the exact
command. You can approve once, approve this kind of action for the rest
of the project, or refuse and say what to do instead.

Refusing is not a failure. "No, use the existing test table instead of
a new test function" is a correction Claude follows in the next step.

### Modes

How often Claude Code asks depends on the **permission mode**. Press
**Shift+Tab** to cycle through the modes; the status line under the
prompt shows the current one. The modes, in short:

| Mode | Behaviour |
|---|---|
| `default` | Asks before edits, commands and network access |
| `acceptEdits` | Edits files and runs simple file commands (`mkdir`, `mv`, `cp`) in the working folder without asking; still asks for other commands |
| `plan` | Reads and plans only; you approve the plan before anything changes (Chapter 11) |
| `auto` | A separate check reviews each action and blocks risky ones; fewer prompts, but not a guarantee of safety. Not available on every plan or model |
| `dontAsk` | Refuses everything that would ask; only actions you allowed in advance run |
| `bypassPermissions` | Skips nearly all checks. Only for throwaway containers or virtual machines |

Which modes appear when you press Shift+Tab depends on your version,
plan and settings. Chapter 14 covers modes, saved rules and settings in
detail. Until then, stay in `default` and read every prompt. It is
slower, and that is the point: you are learning what Claude does before
you decide what it may do without asking.

## Interrupting with Esc

Press **Esc** while Claude is working to stop it. Use it as soon as you
see it going the wrong way: reading the wrong part of the project,
starting a rewrite you did not ask for, or running a command you do not
want. What it already did stays done; Esc only stops what comes next.
Then type a correction:

```text
Stop. Keep the format string as it is; only change the test.
```

Interrupting early saves time and tokens. A wrong approach that runs for
three minutes produces three minutes of changes to undo.

## Undo: checkpoints and rewind

Claude Code saves a **checkpoint** before Claude edits files. You can go
back to one:

- Press **Esc twice** on an empty prompt, or
- type `/rewind` (also available as `/checkpoint` and `/undo`).

A list of your earlier prompts appears. Pick the point you want to go
back to. You can restore the code, the conversation, or both, or have
the conversation from that point summarised.

Try it. Ask for a change:

```text
Change the output so it prints both values, for example "21.5C = 70.7F".
Update the test. Run go test.
```

Approve the edits and the test run, and check the result yourself:

```bash
go run . 21.5C
```

Then press Esc twice, choose the prompt you just sent, and restore the
code. Run the program again: it prints `70.7F` again, as before.

### Checkpoints are not version control

Checkpoints are an undo button for the current session. They are not a
replacement for Git:

- They track the edits Claude makes with its edit tools. Files changed
  by **shell commands** (`rm`, `mv`, a code generator, `go mod tidy`) and
  changes you make yourself in your editor are not tracked the same
  way.
- They belong to a session on your computer. They are not a history you
  can share, review, or keep for months.
- They have no messages. A Git commit says *why* something changed.

Part 2 sets up Git, and from then on every working state is a commit.
Use rewind for "that last step was wrong", and Git for everything else.

::: warn
Before you let Claude run a command that deletes or moves files, make
sure the current state is committed. Rewind is not the safety net for
that.
:::

## Shell mode with `!`

Sometimes you want to run a command yourself, inside the session. Type
`!` at the start of the prompt, then the command:

```text
! go test ./...
```

The command runs directly, without going through the model, and its
output is added to the conversation. Claude sees it, so the next prompt
can refer to it: "the test above fails, why?". This is faster and uses
fewer tokens than asking Claude to run the command for you.

## Mentioning files with `@`

Type `@` and the start of a file name; Claude Code completes it. The
file's content is included in your prompt:

```text
Look at @main_test.go and tell me which inputs are not tested.
```

Without the mention, Claude would probably find and read the file
anyway. With it, you save a step and make clear which file you mean. A
folder name after `@` includes a listing of the folder. Very large files
are not included whole.

## Images

You can paste a screenshot into the prompt: an error dialog, a page
that renders wrong, a design sketch. Paste with **Ctrl+V** (Cmd+V in
iTerm2 on macOS, Alt+V on Windows), drag the file into the terminal, or
give the path to an image file. Chapter 23 uses this for the Snipbox
pages.

## Seeing what the session uses

Everything in the conversation takes room in the **context window**, the
amount of text the model can consider at once. Two commands show the
state:

- `/context` shows how full the context window is, and with what: the
  system instructions, your `CLAUDE.md` files, the conversation, tool
  output.
- `/usage` shows what the session has used, and on a subscription how
  close you are to your limits.

Chapter 13 is about what to do when the context fills up.

## Side questions with `/btw`

Sometimes you have a quick question that has nothing to do with the
task, such as the meaning of a format verb. Asking it as a normal prompt
adds it to the conversation, where it takes room for the rest of the
session. `/btw` asks it on the side:

```text
/btw what does %.1f mean in a Go format string?
```

The answer is shown, but the question and answer do not stay in the
conversation.

## A few more keys

| Key | What it does |
|---|---|
| Ctrl+J | New line in the prompt (Shift+Enter in many terminals) |
| Ctrl+R | Search earlier prompts |
| Ctrl+G | Edit the prompt in your text editor |
| Ctrl+B | Move a running command or helper to the background |
| Esc | Stop Claude, or close a dialog |
| Esc Esc | Open the rewind list (on an empty prompt) |
| Shift+Tab | Next permission mode |

You can type a new prompt while Claude is working. It is queued and
sent when the current turn ends.

::: try-this
In the `temps` session, run `! go test -v ./...`. Then ask: "Which of the
test cases above would fail if convert forgot to uppercase its input?"
Claude answers from the output that `!` put into the conversation.
:::

## Homework

Files are in `exercises/04/homework/`. Use your copy of
`exercises/04/temps/`.

::: homework
### Problem 1 — Name the tool

Open `exercises/04/homework/01-session.txt`. For each line of the session
excerpt, write which kind of tool was used and whether Claude Code asked
for permission in the default mode.

### Problem 2 — Rewind

In the `temps` session, ask Claude to add Kelvin (`300K`) as a third
input unit, converting to Celsius. Check with `go run . 300K`. Then
rewind the code to before that prompt and check that `go run . 300K`
fails again. Write down the steps you took.

### Problem 3 — Shell mode or prompt

Run the tests twice: once with `! go test ./...`, once by asking "run the
tests". Write down two differences you notice.

### Problem 4 — Interrupt

Ask: "Rewrite this program with the cobra library and subcommands." As
soon as you see Claude start, press Esc. Then write a prompt that
redirects it to something smaller: add a `-precision` flag, with the
standard library. What happened to any changes made before you pressed
Esc?

### Challenge — When rewind cannot help

Name three situations in which `/rewind` cannot bring back what you
lost, but a Git commit could. For each, say why.
:::

Stuck or finished? Open the
[homework solutions page](04-how-a-session-works-solutions.html).
