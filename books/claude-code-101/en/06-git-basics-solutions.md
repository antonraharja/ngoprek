# 06. Git basics — Homework solutions

Solution files are in `exercises/06/homework/solutions/`.

## Problem 1 — Read the status

**How to think about it.** `git status` has up to three sections. Each
section is one state. A file can appear in two sections when part of its
change is staged and part is not. Files that appear in no section are
either unchanged since the last commit, or ignored.

**Worked solution.**

| File | State |
|---|---|
| `store.go` | staged (new file) |
| `handlers.go` | staged **and** modified but not staged |
| `main.go` | modified but not staged |
| `store_test.go` | untracked |
| `snipbox`, `snipbox.db`, `.env` | ignored (not listed, and should be in `.gitignore`) |
| `go.mod`, `.gitignore` | unchanged since the last commit |

`handlers.go` is in two states because it was changed, staged with
`git add`, and then changed again. The staging area holds the first
change. The second exists only in the working tree. A commit made now
would contain the first change and not the second.

To put everything into the next commit:

```bash
git add handlers.go main.go store_test.go
git commit
```

`git add .` would also work here, *if* the `.gitignore` really covers the
binary, the database and `.env`. That "if" is why naming the files is the
safer habit when you are not sure.

**Common mistakes.**

- Reading "Changes to be committed" for `handlers.go` and assuming the
  whole file is staged. Run `git diff --staged handlers.go` and
  `git diff handlers.go` to see the two parts.
- Listing ignored files as untracked. Untracked files are listed;
  ignored files are not.

## Problem 2 — Write a .gitignore

**How to think about it.** For each file, ask two questions. Can it be
made again from the other files? Does it hold something private? If
either answer is yes, ignore it. Source files, templates, styles,
`go.mod`, `go.sum`, `CLAUDE.md` and `.env.example` stay.

**Worked solution.** `exercises/06/homework/solutions/02-dot-gitignore`:

```text
# Built program
/snipbox
/snipbox.exe

# SQLite database and its side files
*.db
*.db-wal
*.db-shm

# Secrets; the example file with fake values is committed
.env
!.env.example

# Coverage output
*.out

# Personal Claude Code notes
CLAUDE.local.md
```

`!.env.example` is not strictly needed here, since `.env` alone does not
match `.env.example`. It becomes needed as soon as someone adds a pattern
like `.env.*`, so it does no harm to keep it.

**Common mistakes.**

- Ignoring `go.sum`. It is generated, but it records the exact versions
  and checksums of the dependencies, so it is committed.
- Ignoring `CLAUDE.md`. It is the shared project instruction file and
  belongs in the repository. `CLAUDE.local.md` is the personal one.
- Writing `snipbox` without the `/`. That also ignores any folder or file
  named `snipbox` anywhere in the tree, for example a future
  `cmd/snipbox/` folder with source code in it.

## Problem 3 — Write the message

**How to think about it.** Read the diff for *what* it does: it adds the
`strings` import, trims the argument, and exits with an error when the
result is empty. Then ask *why*: an argument of only spaces used to print
`snipbox: ` with nothing after it.

**Worked solution.** `exercises/06/homework/solutions/03-commit-message.txt`:

```text
Reject a blank name argument

Trim spaces from the argument and exit with status 2 and a message on
stderr when nothing is left, so that "snipbox ' '" no longer prints
"snipbox: " with an empty name.
```

**Common mistakes.**

- "Update main.go". The file name is in the diff already; the subject
  should say what changed in behavior.
- "Added validation and trimming and an import". Past tense, and a list of
  edits instead of one purpose.
- A body that repeats the code. "Call strings.TrimSpace on os.Args[1]"
  tells the reader nothing the diff does not.

## Problem 4 — Check Claude's commit

**How to think about it.** Answer from Git, because Git is the record.
Claude's summary of what it did is a second opinion, not the source.

**Worked solution.** Commands that answer the three questions:

```bash
git log --oneline -3        # how many new commits, and their subjects
git show --stat HEAD        # files in the newest commit
git show --stat HEAD~1      # files in the one before, if there are two
git show HEAD               # the lines, to compare with the subject
```

Possible results, and what to do:

- **One commit with both changes.** Claude grouped them. That is not
  wrong, but they are unrelated, so two commits are better. Ask: "Split
  the last commit into two commits, one per change." Chapter 07a explains
  the `git reset` it will use.
- **Two commits, one file each, subjects match.** Done.
- **An extra file in a commit**, such as a built binary. Your
  `.gitignore` is missing a line. Fix `.gitignore` first, then remove the
  file from the commit (Chapter 07a).

## Challenge — Who changed it

**Worked solution.** For a line containing `os.Exit(2)`:

```bash
git blame -L 9,12 main.go
git log -S "os.Exit(2)" --oneline
```

They agree when the line was written once and never touched again. They
disagree when the line was changed later: `blame` shows the *last* commit
that touched each line (a later reformat, for example), while `log -S`
lists every commit that changed how many times the text occurs, so it
includes the commit that first added it. If the text was moved but not
changed, `log -S` shows neither the move nor the reformat, and `blame`
shows the move. Use `blame` to find the latest change, and `log -S` to
find the origin.
