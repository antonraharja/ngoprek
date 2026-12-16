# 19. Small steps and commits

The chapters of this part each ended the same way: a check, a diff you
read, a commit. This chapter makes that a routine you follow without
thinking about it, and adds the last feature of Snipbox v1, search, as
the example.

The reason for small steps is not tidiness. Each step is a point you
can return to, a diff small enough to review honestly, and a test run
that tells you which change broke something. A session that produced
600 lines over two hours, uncommitted, has none of these. When the
result is wrong, the only options are to keep it or throw it all away.

## The loop

```text
1. git status            clean working tree, right branch
2. plan                  plan mode for anything that is not trivial
3. one change            one prompt, one purpose
4. check                 go vet, go test, and the command that shows it works
5. read the diff         git diff, every line
6. commit                one commit for the step
7. next step, or /clear  new task, new context
```

Step 1 is the one people skip. If the tree is not clean when you start,
your next diff mixes your own unfinished work with Claude's, and you
cannot tell which lines came from where.

Step 7 matters more with an agent than without. After a commit, the
details of the finished step are in Git, not in your head. They do not
need to be in the session's context either. A new task in a clean
context gets Claude's full attention, and `CLAUDE.md` and the spec are
loaded again anyway ([Chapter 13](13-the-context-window.html)).

## How big is a step

A step is small enough when:

- you can describe it in one commit subject line without "and";
- its diff takes a few minutes to read, not half an hour;
- it has its own check: a test that passes, or a `curl` that shows the
  new behaviour.

"Add search" is a feature. In Snipbox it splits naturally along the
layers, the same way the first feature did in
[Chapter 16](16-first-feature.html):

1. The store learns to search: `ListSnippets(query, limit)`, with
   escaping of `%` and `_`, and a store test.
2. The home page uses it: read `q`, pass it on, show the form.

After step 1 the app behaves exactly as before (the handler passes an
empty query), and the tests prove it. After step 2 the feature is
visible.

## A branch per feature

Even working alone, a branch per feature costs one command and buys a
clean `main`: if the feature turns out wrong, `main` never saw it.

```bash
git status
git switch -c search
```

    Switched to a new branch 'search'

Then the first step, in plan mode:

```text
Step 1 of 2 for search (spec.md, GET /): only the store.
ListSnippets gets a query parameter: ListSnippets(query string, limit int).
A non-empty query matches title or body with LIKE; %, _ and \ in the
query match themselves. Update the one caller to pass "" for now.
Add a store test: "100%" finds "100% done" and not "1000 done".
Done when go vet ./... and go test ./... pass. Do not touch templates.
```

"Step 1 of 2" tells Claude that a second step exists, so it does not
try to finish the feature in this one. "Update the one caller" names
the side effect of changing a signature before Claude discovers it.

The check passes, and the diff is 37 lines over three files:

     handlers.go   |  2 +-
     store.go      | 24 +++++++++++++++++++++---
     store_test.go | 16 +++++++++++++++-
     3 files changed, 37 insertions(+), 5 deletions(-)

The heart of it, from `store.go`:

```go
	sqlText := `SELECT id, title, body, created FROM snippets`
	var args []any
	if query != "" {
		sqlText += ` WHERE title LIKE ? ESCAPE '\' OR body LIKE ? ESCAPE '\'`
		pattern := "%" + escapeLike(query) + "%"
		args = append(args, pattern, pattern)
	}
	sqlText += ` ORDER BY id DESC LIMIT ?`
```

The SQL text is built from fixed pieces; the user's input only ever
travels as `args`. That is the line to check in this diff. Then commit
and start step 2 in a fresh context, or continue if the session is
short.

```text
Step 2 of 2 for search: read q in home (spaces trimmed), pass it to
ListSnippets, and add the GET form with field q to home.html, keeping
the searched value in the field. Done when go test ./... passes and
curl "localhost:4000/?q=..." filters the list.
```

Check it with two snippets, `100% done` and `1000 done`:

```bash
curl -s "localhost:4000/?q=100%25" | grep -o '<a href="/snippets/[0-9]*">[^<]*</a>'
curl -s "localhost:4000/?q=done"   | grep -o '<a href="/snippets/[0-9]*">[^<]*</a>'
```

    <a href="/snippets/1">100% done</a>

    <a href="/snippets/2">1000 done</a>
    <a href="/snippets/1">100% done</a>

(`%25` is `%` encoded for a URL.) Commit, then merge the branch:

```bash
git switch main
git merge --no-ff search
git log --oneline --graph
```

    *   1293330 Merge branch 'search'
    |\
    | * fb48968 Home page: search form with q
    | * f6f3161 Store: search title and body with LIKE, escaping % and _
    |/
    * fc3143f Add /snippets/{id}/raw as text/plain
    * 3a9e7e5 Add store and handler tests
    * 510d22a Add creating, viewing and listing snippets
    * fb84777 Add server skeleton with required flags and /healthz

That is the whole history of Snipbox v1: seven commits, each with one
purpose. `--no-ff` keeps the merge commit, so the two search commits
stay visible as one feature. Whether you want that or a straight line
(`git merge` with fast-forward, or a rebase) is a team convention; pick
one and write it in `CLAUDE.md`. In Part 2 you pushed branches and
opened pull requests ([Chapter 09](09-pull-requests.html)); with a
remote, step 7 of the loop becomes a push and a pull request.

## Commit messages

Claude writes reasonable commit messages, because it has just read the
diff. Still read each one before it is used. The project settings from
Part 3 put `git commit` in the `ask` list, so you see the command
first.

A message has a subject line and, when useful, a body:

    Add creating, viewing and listing snippets

    Store: CreateSnippet, Snippet, ListSnippets. Handlers for /, /snippets/new,
    POST /snippets and /snippets/{id}, with templates embedded in the binary.
    Invalid input gives 422 with the form filled in again.

- **Subject**: what the commit does, in the imperative ("Add", "Fix",
  "Remove"), at most about 72 characters, no full stop.
- **Body**: what a reader of `git log` in a year needs and cannot see
  in the diff: why, which alternatives were rejected, what is
  deliberately not done.
- **Not**: "Update files", "Fix bug", "Changes from Claude", a list of
  every file touched (the diff has that), or a summary of the
  conversation.

To keep messages consistent, put the convention in `CLAUDE.md`, for
example "Commit subjects: imperative, under 72 characters, no
prefixes". Claude Code also adds an attribution trailer to commits it
creates; the `attribution` setting controls it
([Chapter 14](14-permissions-and-settings.html)).

## Undo: which tool

There are several ways back, and they work at different levels.

| Situation | Tool |
|---|---|
| Claude is going the wrong way, right now | Esc to interrupt, then say what to do instead |
| The last few prompts were a wrong turn, nothing committed | `/rewind` (or Esc Esc) to a point before them: code, conversation, or both |
| Uncommitted changes in some files are wrong | `git restore <file>`; `git clean -n` then `-f` for new files |
| A whole uncommitted step should go | `git restore .` and `git clean` |
| A commit was wrong, and it is already merged or pushed | `git revert <commit>` |
| A commit on your own unpushed branch was wrong | `git reset` ([Chapter 07](07-branches-and-undo.html)), with care |
| A whole feature branch was wrong | `git switch main` and delete the branch |

`/rewind` and Git solve different problems. Checkpoints track the
edits Claude made with its edit tools during a session. They are
quick, they can rewind the conversation together with the code (so the
wrong idea leaves the context too), and they are local to the session.
They do not track changes made by shell commands, and they are not a
history anyone else can see. Git is the record: it covers every file,
survives the session, and is shared.

The practical rule: within a step, `/rewind` is the fast way back.
Once a step is committed, Git is the way back. With small commits you
rarely need anything heavier than `git restore`.

A `git restore` in practice. An experiment left a change and a new file:

```bash
git status --short
```

     M store.go
    ?? notes.txt

```bash
git restore store.go
git clean -n
git clean -f
```

    Would remove notes.txt
    Removing notes.txt

`git clean -n` lists what would be deleted. Always run it before `-f`:
untracked files are not in Git, so `clean -f` cannot be undone.

And a revert, when the search form turned out to be wrong after the
merge:

```bash
git revert --no-edit fb48968
```

    [main 30e551f] Revert "Home page: search form with q"
     Date: Wed Dec 16 12:14:32 2026 +0700
     2 files changed, 1 insertion(+), 8 deletions(-)

The revert is a new commit that undoes the old one. The history keeps
both, which is what you want on a shared branch. Because the store step
was a separate commit, reverting the form leaves the store's search in
place, tested and unused. With one big commit, there would be nothing
to revert except everything.

::: try-this
In a session, ask Claude for a change you do not intend to keep, let
it edit two files, then press Esc twice and rewind to before the
prompt, restoring the code. Check with `git status` that the working
tree is clean again. Then do the same with a change Claude makes by
running a shell command (for example `go mod tidy` after adding an
import), and check what `/rewind` restores and what it does not.
:::

## Keeping sessions focused

- **One feature per session.** Start the session for search, end it
  after the merge. `/clear` before the next feature.
- **Write down what is not finished.** If a step is half done at the
  end of the day, commit nothing broken; write the state into a short
  note (what is done, what is next, what you found out) and start the
  next session with it.
- **Notice drift.** When Claude starts editing files that have nothing
  to do with the step, stop it. "Only store.go and store_test.go in
  this step" is a fine thing to say in the middle of a session.
- **Do not let side findings ride along.** Claude notices a bug in
  another file while working on search. Good: write it down, finish the
  step, commit, then fix the bug as its own step with its own test and
  commit. A commit that says "Add search" and also changes error
  handling elsewhere is one nobody can review or revert cleanly.

## Homework

Files are in `exercises/19/homework/`.

::: homework
### Problem 1 — Split a prompt

`exercises/19/homework/01-big-prompt.txt` asks for a whole tagging
feature in one prompt. Split it into steps, each ending in one commit.
For each step, say how you check it.

### Problem 2 — Commit messages

`exercises/19/homework/02-diffs.txt` has three diffs from the Snipbox
repository without their messages. Write a message for each.

### Problem 3 — Which way back

For each situation, name the tool and the command:

1. Claude has edited four files over the last two prompts, nothing is
   committed, and you realise the approach is wrong.
2. Yesterday's commit on `main`, already pushed, broke the raw view.
3. Claude ran `go get` for a module that `CLAUDE.md` does not allow,
   and `go.mod` and `go.sum` changed. Nothing else changed.
4. You are on a feature branch with three commits, not pushed, and the
   last commit should not exist.

### Challenge — Search again

Make a branch from the commit before search (`git switch -c search-2
<commit>`), and build search again in two steps with your own prompts.
Compare your two commits with the ones in this chapter: the file
lists, the size, and the messages.
:::

Stuck or finished? Open the
[homework solutions page](19-small-steps-solutions.html).
