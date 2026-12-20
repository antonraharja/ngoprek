# 05. Why version control

Part 1 ended with Claude reading and changing files in a folder. That is
the whole point of an agent, and it is also the risk. In one turn Claude
can edit ten files, run a formatter over the whole project, and delete a
file it decided was unused. Some of those changes are what you asked for.
Some are not. Without a record of what the folder looked like before, you
cannot tell which is which.

Version control is that record. This part of the book teaches Git, the
version control system that almost every project uses, and GitHub, the
service where most Git repositories are shared. If you have used Git
before, read this chapter anyway: it explains how the habits change when
the one making most of the edits is an agent.

## What Git records

Git keeps the history of a folder, called a **repository**. You decide
when to save a snapshot of the files. Each snapshot is a **commit**, and
it records:

- the full content of every tracked file at that moment,
- who made it and when,
- a message that says what changed and why,
- the commit that came before it.

Commits form a chain. From any commit you can see the files exactly as
they were, compare two commits line by line, or bring the folder back to
an earlier state. Nothing in the chain is lost when you make a new commit.

Chapter 6 shows the commands. This chapter is about why they matter more
when you work with Claude.

## An agent changes many files at once

When you edit code by hand, you know what you touched. You typed every
line. When Claude edits code, you read a summary of what it did, and the
summary is written by the same model that made the changes. It is usually
accurate. It is not a substitute for looking.

Git gives you a way to look that does not depend on the summary:

```bash
git status      # which files changed
git diff        # every changed line, in the files Git already tracks
```

`git status` lists files that were changed, added or deleted since the
last commit. `git diff` shows the lines. Together they answer the only
questions that matter after a turn: what changed, and is that what I
wanted?

This is the core habit of the whole book:

1. Commit, so that the working folder is clean.
2. Ask Claude for one change.
3. Read `git status` and `git diff`.
4. Keep the change (commit it) or throw it away.

The file `exercises/05/prompts.txt` has the commands and a few prompts
that keep Git in this loop.

Step 1 is what makes step 4 possible. If the folder already held an hour
of your own uncommitted work, Claude's changes would be mixed into it,
and "throw it away" would throw away yours too.

::: note
Claude Code has its own `/diff` command, which shows the changes in the
working folder, including the edits Claude made in this session. It is a
convenient view inside the session. `git diff` works the same way in
every terminal, editor and review tool, and it is what the rest of the
book uses.
:::

## Commit before a large change

Some prompts are small: rename a function, fix a typo in a template.
Others are large: "add accounts", "move the handlers into their own
package", "upgrade every dependency". Before a large prompt, commit. Then
the large change has a clean starting point, and if the result is wrong
you can return to that point with one command.

A rule that works: if you would be annoyed to lose what is in the folder
now, commit it before you press Enter.

A commit does not have to be perfect. On a branch of your own (Chapter 7)
you can commit "work in progress" and tidy the history before anyone else
sees it. An ugly commit you can rewrite is better than no commit.

## Checkpoints and commits

Claude Code keeps its own undo history inside a session. Press `Esc`
twice on an empty prompt, or type `/rewind` (aliases `/checkpoint` and
`/undo`), and you can roll the code, the conversation, or both, back to
an earlier message. Chapter 4 showed this.

Checkpoints and commits look similar. They are for different things.

| | Checkpoints (`/rewind`) | Git commits |
|---|---|---|
| Who makes them | Claude Code, automatically, as you send prompts | You, or Claude when you ask |
| Where they live | Claude Code's session data on your machine | The repository, and every copy of it |
| What they are for | Undoing the last few turns of this session | The permanent history of the project |
| Shared with others | No | Yes, after a push |
| Have a message | No, they follow your prompts | Yes |
| Work outside Claude Code | No | Yes: every editor, CI system and code host reads them |

Use checkpoints for quick course corrections while you work: Claude went
in the wrong direction two prompts ago, so you rewind and try a better
prompt. Use commits for everything you want to keep.

::: warn
Rewind is built around the edits Claude makes with its file editing
tools. Changes made by shell commands, for example a file deleted with
`rm`, a database file changed by a migration, or a package installed with
`go get`, are not something to expect `/rewind` to undo. A commit made
before the prompt covers files in the repository whatever changed them.
:::

## Every change is reviewable

A commit is also a unit of review. When each commit holds one change with
a message that says what and why, then:

- you can read the history and understand how the code got here,
- a reviewer, human or Claude, can look at one commit at a time,
- a bad change can be undone on its own, without losing the good changes
  around it (Chapter 07a, `git revert`),
- `git log -S` and `git blame` can find which commit introduced a line,
  which is the first step of most bug hunts.

This is why later parts of the book ask for small commits. In Part 4 you
build Snipbox one feature at a time, each in its own commit. In Part 6
each security fix is its own commit with its own test. That would be
hard to keep straight without Git, and easy with it.

## Branches keep experiments apart

A **branch** is a separate line of commits. You can try something on a
branch, and `main` stays as it was. If the experiment works, you merge it.
If it does not, you delete the branch. Chapter 7 covers this.

With an agent, branches make it cheap to try things. "Try replacing the
hand-written SQL with a query builder" is a large change of uncertain
value. On a branch it costs nothing to try and nothing to abandon.

## GitHub: the shared copy

Git works entirely on your machine. GitHub (Chapter 8) hosts a copy of the
repository on a server. That gives you:

- a backup that is not on your laptop,
- a place where others can read, clone and contribute,
- **pull requests** (Chapter 9): a page where a set of commits is
  discussed and reviewed before it is merged into `main`,
- automation: tests that run on every push, and, in Chapter 32, Claude
  itself running in GitHub Actions to review or answer in pull requests.

Several Claude Code features expect a Git repository with a remote. The
`/security-review` command in Chapter 26, for example, reviews the
difference between your branch and the default branch on the `origin`
remote. Claude Code can also commit, create branches and open pull
requests for you; Chapter 6 and Chapter 9 show how, and what to check
before you accept what it wrote.

## What goes wrong without it

Some situations that Git turns from a lost afternoon into one command:

- **"It worked an hour ago."** Without Git you try to remember what
  changed. With Git, `git diff` shows exactly what changed since the last
  commit, and `git log` shows the commits since then.
- **"Claude deleted a file I needed."** `git restore <file>` brings it
  back, if it was committed.
- **"The refactor broke something, but I also fixed a bug in the middle
  of it."** With small commits, `git revert` undoes the refactor commit
  and keeps the fix.
- **"Which change made the tests fail?"** `git bisect`
  (Chapter 06a) can search the history for the first failing commit.
- **"I need to show someone what I changed."** Push a branch and open a
  pull request.

::: try-this
Think of the last time you lost work, or broke something and could not
tell how. Write down which of the commands in the list above would have
helped. You will meet every one of them in Chapters 6 to 9 and their
continuation pages.
:::

## What you need for this part

- Git 2.31 or newer. Check with `git --version`. On Windows, install Git
  for Windows; it also provides Git Bash, which Claude Code uses for its
  Bash tool on native Windows (Chapter 2). On macOS, Git comes with the
  Xcode command line tools, or from Homebrew. On Linux and WSL, use the
  distribution's package (`sudo apt install git` on Ubuntu).
- For Chapters 8 and 9, a GitHub account and, optionally, the GitHub CLI
  `gh`.

The examples in this part are typed by you. Each chapter also shows the
prompt you would give Claude for the same job, because both skills are
needed: you should be able to read and run every Git command Claude runs
for you, and know when its result is wrong.

## Homework

This homework has no single right answer, so it has no solutions page.

::: homework
### Problem 1 — Your Git

Run `git --version` and write down the version. If it is older than 2.31,
or Git is missing, install or update it now.

### Problem 2 — Commit or not

For each prompt, decide whether you would commit before sending it, and
write one sentence why:

1. "Fix the typo in the page title."
2. "Move all database code into a package called `store`."
3. "Update every dependency to its latest version."
4. "Explain what `handlers.go` does." (Claude only reads.)

### Problem 3 — Checkpoint or commit

You asked Claude for a change two prompts ago, and you do not like where
it went. Nothing has been committed since. Write which tool you would
use to go back, a checkpoint or a commit, and what you would do
differently next time.
:::

Continue with [Chapter 6](06-git-basics.html).
