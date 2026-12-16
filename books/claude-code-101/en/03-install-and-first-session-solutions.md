# 03. Installing and the first session — Homework solutions

Answers to Problems 1 and 4 depend on your computer. The solutions say
what a good answer contains.

## Problem 1 — Your installation

**How to think about it.** The point of writing this down is that you
will need it later: when something breaks after an update, or when a
colleague asks how you set it up.

**Worked solution.** A complete answer looks like this:

    Version: 2.1.348 (Claude Code)
    Installed with: native installer (curl ... install.sh | bash)
    Updates: by itself in the background; claude update to update now
    claude doctor: no problems

If you used Homebrew or WinGet, the third line is "no, I run brew
upgrade claude-code" (or `winget upgrade Anthropic.ClaudeCode`).

**Common mistake.** Installing twice, once with the native installer
and once with a package manager, and then not knowing which `claude`
runs. `which claude` (or `where claude` on Windows) shows the one your
shell finds first. Remove the other.

## Problem 2 — A second program

**How to think about it.** The prompt needs three things: what the
program reads (standard input, line by line), what it writes (the same
lines, last first), and any constraint you care about (standard library
only). Then the check is yours: run it with known input and read the
code.

**Worked solution.** A prompt that works:

```text
Create a Go module named example.com/reverse in this folder. main.go reads
lines from standard input until EOF and prints them in reverse order.
Standard library only. If reading fails, print the error to stderr and
exit with status 1. Run it with: printf 'one\ntwo\nthree\n' | go run .
```

A program that does this is in
`exercises/03/homework/solutions/02-reverse/main.go`:

```go
var lines []string
sc := bufio.NewScanner(os.Stdin)
for sc.Scan() {
	lines = append(lines, sc.Text())
}
if err := sc.Err(); err != nil {
	fmt.Fprintln(os.Stderr, "reverse:", err)
	os.Exit(1)
}
slices.Reverse(lines)
```

Running it:

```bash
printf 'one\ntwo\nthree\n' | go run .
```

    three
    two
    one

With empty input it prints nothing and exits with status 0, which is
what a Unix filter should do.

**Common mistakes.** Not checking `sc.Err()` after the loop. The loop
ends both at the end of the input and on an error, and only `Err` tells
them apart. If your prompt did not ask for error handling and Claude
left it out, that is the lesson: what you do not ask for, you may not
get. A second point: `bufio.Scanner` refuses lines longer than 64 KB by
default. For a homework program that is fine; for a real tool you would
ask about it.

## Problem 3 — Print mode

**How to think about it.** Print mode is one prompt in, one answer out.
The second command combines it with a pipe, so Claude sees the
program's output as part of the prompt.

**Worked solution.**

```bash
claude -p "In two sentences: what does main.go in this folder print?"
go run . | claude -p "Today is the date on the first line. Is the number of days left in the year right?"
```

Differences you could write down (any one is enough):

- Print mode exits after one answer; there is no conversation to
  continue with a follow-up question.
- Print mode does not stop and ask for permission; it is for questions,
  not for changes you want to approve step by step.
- Print mode can be used in a pipe or a script, like `grep` or `jq`.

**Common mistake.** Asking print mode to "fix" something and expecting
an interactive approval. Use an interactive session for changes.

## Problem 4 — Continue or resume

**How to think about it.** Both commands bring back a saved
conversation. They differ in which one.

**Worked solution.**

- `claude -c` continues the **most recent** conversation in the current
  folder. Use it when you just left and want to pick up where you
  stopped.
- `claude -r` shows a **list** of earlier conversations to choose from.
  Use it when you want an older one, for example the conversation from
  yesterday about the login bug rather than this morning's about the
  CSS.

After `claude -c`, the question "What did I ask you in this
conversation?" gets an answer that quotes your earlier question. In a
new session (plain `claude`), the same question gets an answer saying
there was no earlier question.

## Challenge — Read before you run

**How to think about it.** Read the script from the top. Look for what
it checks, what it downloads and from where, what it verifies, and where
it writes.

**Worked solution.** The Linux and macOS installer (December 2026) does
these things, among others:

1. It refuses to run under `sudo`, because Claude Code installs into
   your home folder and needs no root access.
2. It needs `curl` or `wget`, and stops if neither is installed.
3. It detects the system with `uname` (macOS or Linux, x64 or ARM64,
   and on Linux whether the C library is musl, as on Alpine). It stops
   on Windows and points to the documentation.
4. It asks the download server for the latest version, then downloads a
   manifest with a SHA-256 checksum for each platform.
5. It downloads the program into `~/.claude/downloads`, compares its
   SHA-256 checksum with the manifest, and deletes the file and stops if
   they differ.
6. It runs the downloaded program with `install`, which sets up the
   `claude` command and shell integration, then deletes the downloaded
   file.

Your list may name other steps; any three that you found in the script
are a correct answer. The habit is what counts: a script piped into
`bash` runs with your user's rights, so knowing what it does is part of
installing it.
