# 19. Small steps and commits — Homework solutions

The files for these problems are in `exercises/19/homework/`.

## Problem 1 — Split a prompt

**Problem.** Split the tagging prompt into steps that each end in one
commit.

**How to think about it.** Find the layers (schema, store, handlers,
templates) and the separate features hidden in the sentence (entering
tags, showing them, filtering, the tag list). Order the steps so that
the app works and the tests pass after each one. Then check the prompt
against the spec: tags are not in it.

**Worked solution.** Step 0 comes before any code:

0. **Spec.** Tags are a new feature. Add them to `spec.md` first: the
   rules for a tag, where they appear, what `?tag=` does together with
   `?q=`, and new acceptance criteria. Check: the spec answers every
   question the steps below would raise. Commit the spec alone.

Then, on a branch `tags`:

1. **Schema and store.** The `snippet_tags` table; `CreateSnippet`
   accepts tags; a function that returns the tags of a snippet. Store
   tests. Check: `go test ./...`. The app behaves as before.
2. **Validation and form.** Parse and validate the tags field (at most
   5, each 1 to 20 of `a-z`, `0-9`, `-`), 422 with a message otherwise;
   save valid tags. Handler tests for valid and invalid input. Check:
   tests, and a `curl` POST with tags followed by `sqlite3` to see the
   rows.
3. **Show tags on the snippet page**, as links to `/?tag=<tag>`.
   Check: a handler test, and the page in a browser.
4. **Filter by tag on the home page**, combined with `q`. Store test
   for the combination, handler test for the parameter. Check: tests,
   and `curl "localhost:4000/?tag=go&q=http"`.
5. **The ten most used tags on the home page.** Store test with known
   counts, including a tie. Check: tests, and the page.

Five commits plus the spec, each reviewable in minutes. Steps 3, 4 and
5 are independent of each other after step 2, and any of them could
wait for a later version.

**Common mistakes.** "Add tests for everything" as a last step. Each
step carries its own tests, so that each commit is known to work.
Leaving the spec out is the other one: without step 0, Claude makes
the open decisions (is a tag case-sensitive? what does `?tag=` do with
an unknown tag?) silently, inside step 2.

## Problem 2 — Commit messages

**Worked solution.** The messages used in the reference repository,
with possible bodies:

Diff 1:

    Add /snippets/{id}/raw as text/plain

    Returns the body exactly as stored, with the same 404 rules as the
    snippet page (shared lookup in snippetFromURL). Linked from the
    snippet page. Test written first.

Diff 2:

    Store: search title and body with LIKE, escaping % and _

    ListSnippets takes a query; an empty query lists as before. The
    pattern is passed as a parameter; escapeLike makes %, _ and \ in the
    query match themselves. The handler passes "" until the form exists.

Diff 3:

    Home page: search form with q

The third diff needs no body: the subject says it, and there is no
decision in it that a reader could not see in eight lines.

**Common mistakes.** "Update handlers.go and home.html" (names files,
says nothing). "Add search" for diff 2 (it does not add search for a
user; the form does). A body that retells the diff line by line. A
body is for the *why* and the *not*: the `""` placeholder in diff 2 is
worth one sentence, because a reader would otherwise wonder whether it
is a mistake.

## Problem 3 — Which way back

**Worked solution.**

1. **Two prompts, four files, nothing committed, wrong approach.**
   `/rewind` (Esc Esc) to the message before the first of the two
   prompts, and restore both code and conversation. The wrong approach
   leaves the context as well as the files. Then check with
   `git status`, because any change made through a shell command is
   not restored by the rewind. If anything is left, `git restore .` and
   `git clean -n`, then `-f`. Alternative without the session: only
   `git restore .` and `git clean`, then `/clear`.
2. **Pushed commit on `main` broke the raw view.**
   `git revert <commit>`, run the tests, push. Never rewrite pushed
   history on a shared branch. Better still: first a test that shows
   the raw view broken, so the revert (or a fix) is proven.
3. **`go get` of a forbidden module.** `git restore go.mod go.sum`.
   The change came from a shell command, so `/rewind` would not undo
   it. Then check that no `.go` file imports the module
   (`go build ./...` fails if one does) and tell Claude why: point at
   the dependency rule in `CLAUDE.md`. If it happened even though the
   rule is there, consider denying `Bash(go get *)` in the project
   settings, so the command needs permission
   ([Chapter 14](14-permissions-and-settings.html)).
4. **Unpushed branch, last commit should not exist.**
   `git reset --hard HEAD~1` if the working tree is clean and the
   commit's changes are not wanted at all; `git reset HEAD~1` to keep
   the changes as uncommitted edits and redo the commit. Check
   `git status` first: `--hard` also discards uncommitted work.

**Common mistakes.** `git reset --hard` as the answer to everything.
It is the only tool in the list that destroys work without a way back
(except through the reflog). Use it when you know exactly what it
throws away.

## Challenge — Search again

**How to think about it.** The commit before search is `fc3143f` in the
reference repository; in yours, find it with `git log --oneline`.

**What to compare.** The reference steps were:

     handlers.go   |  2 +-
     store.go      | 24 +++++++++++++++++++++---
     store_test.go | 16 +++++++++++++++-
     3 files changed, 37 insertions(+), 5 deletions(-)

and

     handlers.go         | 4 +++-
     templates/home.html | 5 +++++
     2 files changed, 8 insertions(+), 1 deletion(-)

Together, compared with the branch point:

```bash
git diff fc3143f search --stat
```

     handlers.go         |  4 +++-
     store.go            | 24 +++++++++++++++++++++---
     store_test.go       | 16 +++++++++++++++-
     templates/home.html |  5 +++++
     4 files changed, 44 insertions(+), 5 deletions(-)

If your first step touched templates, the prompt let it. If your diff
is much larger, look for what was added beyond the spec: a search
results count, highlighting, case-sensitivity options. Each is a
feature you did not ask for. If your store test does not include the
`%` case, run the mutation from [Chapter 18](18-tests.html): remove
`escapeLike` from the pattern and see whether any test fails.
