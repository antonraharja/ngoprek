# Part 4 project: Snipbox v1

This project builds Snipbox v1 from the spec, from an empty module to
a merged search feature, in small committed steps. The chapters of
Part 4 walked through every step once. Here you do all of them in one
repository, with your own judgement at each review.

## What to build

The app described in `spec.md` from the Part 3 project:

- `GET /`: the newest 50 snippets, with search (`q`).
- `GET /snippets/new` and `POST /snippets`: create, with validation
  (422 with the form and messages) and a 303 to the new snippet.
- `GET /snippets/{id}`: the snippet, HTML-escaped; 404 for bad ids.
- `GET /snippets/{id}/raw`: the body as `text/plain`.
- `GET /healthz`.
- Required `-addr` and `-db` flags with no defaults.
- Store and handler tests.

The result should pass every acceptance criterion in the spec.

## Files

In `projects/03-snipbox-v1/`:

- [`prompts.txt`](../projects/03-snipbox-v1/prompts.txt): the prompts
  in order, ten steps, with the commands you run yourself marked
  `(you)`. Use them as a starting point; your own wording is fine.
- `starter/`: the files from the Part 2 and Part 3 projects (`spec.md`,
  `CLAUDE.md`, `dot-claude/settings.json`, `dot-gitignore`), with a
  [`readme.md`](../projects/03-snipbox-v1/starter/readme.md) that says
  how to set up a repository from them. If you did those projects,
  use your own repository instead.
- `finished/`: the reference Snipbox v1, with its `CLAUDE.md`,
  `spec.md` and [`readme.md`](../projects/03-snipbox-v1/finished/readme.md).
  `CLAUDE.md` there has the layout as it is after this part (with
  `app.go`) and a rule for commit subjects. The `finished/` folder is
  not a Git repository; the history in
  [Chapter 19](19-small-steps.html) shows how it was built.

## Steps

The ten steps of `prompts.txt`:

1. The module (yourself).
2. The skeleton, in plan mode ([Chapter 15](15-scaffolding.html)).
3. The store for snippets.
4. Handlers and templates.
5. The stylesheet ([Chapter 16](16-first-feature.html) for 3 to 5).
6. Tests for what exists ([Chapter 18](18-tests.html)).
7. The raw view, test first.
8. Search in the store, on a branch ([Chapter 19](19-small-steps.html)).
9. Search on the home page, then merge.
10. An acceptance check against the spec.

After each step: `go vet ./...`, `go test ./...` (from step 6 on),
the check the prompt names, `git diff`, every line read, one commit.
`/clear` between steps that do not continue each other.

## Rules for this project

- **One commit per step.** If a step needs a fix, the fix goes into the
  same commit before you commit, or into its own commit afterwards
  with its own message. Not into the next step.
- **Nothing beyond the spec.** If Claude adds a feature that is not in
  `spec.md` (a "latest" line, a snippet count, syntax highlighting),
  remove it in the same step. If you think it belongs, change the spec
  first, in its own commit.
- **Bugs get a test.** Anything that goes wrong during the project and
  that a test could have caught gets that test, written first
  ([Chapter 17](17-running-and-debugging.html),
  [Chapter 18](18-tests.html)).
- **The spec wins.** When the code and the spec disagree, decide which
  is wrong. Fix the code, or change the spec in its own commit. Do not
  leave them disagreeing.

## Hints

- Start every step with `git status`. A clean tree is the only way to
  get a diff that contains only the step.
- When a plan proposes a file or a dependency that is not in
  `CLAUDE.md`, ask why before approving.
- Step 10 is a prompt that only reads and runs. Expect it to report at
  least one criterion without an automated test. The reference has one:
  criterion 8, the body length limit, is checked only by hand
  ([Chapter 18](18-tests.html), Problem 1, has the test). Decide
  whether to add it; the reference leaves it as a homework.
- If the session gets long, commit what works, write a few lines on
  what is next, `/clear`, and continue from the note.

## What you cannot use yet

No accounts, no private snippets, no deleting, no pagination: they are
under *Later* in the spec and come in Part 5. No security headers, no
rate limits, no structured logging: Part 6. The `log` package is
enough for v1.

## Done?

Check the result against the reference, behaviour first:

```bash
go vet ./...
go test -race ./...         # or go test ./... without a C compiler
git log --oneline --graph
```

Then run the server and go through the acceptance criteria in the
spec yourself, with `curl` and a browser. Every criterion should hold.
Your history should read like the one in [Chapter 19](19-small-steps.html):
a handful of commits, each with one purpose, and a search branch
merged at the end. Your code will not be identical to `finished/`; the
behaviour should be.

Continue with [Chapter 20](20-reviewing-code.html), which starts
reviewing the code you have.
