# 11. Plan mode and specs

For a one-line fix, a prompt is enough. For a feature that touches
several files, the cheapest moment to find a mistake is before any code
exists. Plan mode makes Claude read the code and write a plan without
changing files. A spec does the same for a whole app: it is the plan
you agree on before the first prompt that writes code.

This chapter covers both. At the end of Part 3 you write the spec for
Snipbox, and Part 4 builds from it.

## What plan mode does

In plan mode Claude can read files, search the repository and run
read-only commands. It does not edit files. It explores, then presents a
plan and waits for your answer. Shell commands outside the read-only set
still ask for permission (or, in auto mode, go through the classifier;
see [Chapter 14](14-permissions-and-settings.html)).

Plan mode is one of the permission modes. There are four ways in:

- **Shift+Tab** cycles through the modes during a session. Press it until
  the status line at the bottom of the screen shows plan mode. On some
  Windows terminals the key is Alt+M.
- **At start**: `claude --permission-mode plan`.
- **For one prompt**: `/plan` followed by the task, for example
  `/plan add search to the home page`.
- **As the default for a project**: set `permissions.defaultMode` to
  `"plan"` in the project settings ([Chapter 14](14-permissions-and-settings.html)).

## A plan for search

Suppose Snipbox lists snippets but has no search yet. In plan mode:

```text
/plan Add search to the home page: a GET form with field q, matching
title and body case-insensitively. % and _ in q match themselves.
Empty q shows the normal list.
```

Claude reads `store.go`, `handlers.go` and the templates, then answers
with a plan. A shortened example:

```text
Plan: search on the home page

1. store.go: add a query parameter to ListSnippets(query string, limit int).
   When query is not empty, add
   WHERE title LIKE ? ESCAPE '\' OR body LIKE ? ESCAPE '\'
   with the pattern "%" + escapeLike(query) + "%".
   SQLite's LIKE is case-insensitive for ASCII only.
2. Add escapeLike(s string) that escapes \, % and _.
3. handlers.go: home reads r.URL.Query().Get("q"), trims it, passes it on.
4. templates/home.html: a form with method="get" and an input named q,
   value set to the current query.
5. store_test.go: tests for a plain match, no match, and "100%"
   not matching "1000".
6. Run go test ./... and go vet ./...
```

Read the plan the way you would read a colleague's design note:

- **Does it do what you asked?** Here, yes.
- **Did it notice something you did not?** Step 1 points out that SQLite
  `LIKE` is case-insensitive only for ASCII letters. A search for `é`
  will not find `É`. That is a decision for you: accept it, or ask for
  another approach.
- **Does it touch anything you did not expect?** A plan that edits
  `main.go` for a search feature would be worth a question.
- **Is there a verification step?** Step 6.

::: try-this
Start a session in any repository you know well, switch to plan mode,
and ask for a plan for a small change you have made before. Compare the
plan with what you actually did. Where does it differ, and is the
difference wrong or just different?
:::

## Answering a plan

When the plan is ready, Claude asks whether to proceed. The options
include approving and letting Claude edit without asking for each file,
approving with manual approval of each edit, and continuing to plan.
The exact labels depend on your version and on which modes are
available to you; read them on screen.

To change the plan, choose to keep planning and say what to change:

```text
Keep the ASCII limitation, but mention it in a comment above
escapeLike. Also add a test for an empty query.
```

You can also edit the plan text yourself: press **Ctrl+G** to open it
in your editor, change it, save and close. Claude continues from your
version.

To leave plan mode without approving, press **Esc** first, then switch
modes. Pressing Shift+Tab at the approval prompt approves the plan.

## When to plan

Plan first when:

- The change touches more than two or three files.
- You do not know the code well, or Claude has not seen it yet in this
  session.
- There is a choice of approach (a library, a schema change, a new
  package).
- A wrong start is expensive: database migrations, anything with
  security, anything that deletes data.

Skip the plan for small, well-defined changes where the prompt already
says everything. A plan for "rename this variable" costs more time than
it saves.

## Specs

A plan covers one change. A **spec** covers the whole app, or a large
part of it: what it does, what it does not do, the technology, the
rules. For a new project, the spec is the first file in the repository.
Claude reads it at the start of every task, so decisions made once stay
made.

A spec is not a long document. Snipbox's is about a page. It has these
sections:

1. **Purpose.** Two or three sentences.
2. **Users and scope.** Who uses it, and what is explicitly *out* of
   scope for this version.
3. **Behaviour.** Each page or endpoint: method, path, what it does,
   status codes.
4. **Data.** Tables and columns, with types and limits.
5. **Technology.** Language, libraries allowed, libraries not allowed.
6. **Configuration.** Every setting, and whether it has a default.
7. **Acceptance criteria.** A list of checks that decide whether the
   version is done.
8. **Later.** Ideas that are not in this version, so they do not creep
   in.

The *Later* section matters. Without it, a good idea mentioned once in
a conversation can turn up in the code.

## Acceptance criteria

Acceptance criteria are the definition of done from
[Chapter 10](10-writing-prompts.html), for the whole version. Write them
so that each one can be checked by a command or by one action in the
browser:

- Weak: "Search works."
- Strong: "`GET /?q=100%25` lists a snippet titled `100% done` and not
  one titled `1000 done`."

- Weak: "Errors are handled."
- Strong: "`POST /snippets` with an empty title answers 422 and shows the
  form again with the message and the entered body."

- Weak: "Configurable."
- Strong: "`snipbox` without `-addr` or `-db` exits with status 2 and
  prints the usage."

Many acceptance criteria become tests directly. Claude can turn the
list into `httptest` tests, and that is a good first task in Part 4
([Chapter 18](18-tests.html)).

## Letting Claude interview you

You know what you want; Claude knows what a spec usually needs to say.
Let it ask:

```text
I want to build Snipbox, a small web app for saving and sharing text
snippets, in Go with SQLite. Interview me to write spec.md. Ask one
question at a time. Cover purpose, scope, pages and endpoints, data,
technology, configuration, acceptance criteria, and what is out of
scope. Do not suggest values for anything I have not decided; ask.
When we are done, write spec.md and nothing else.
```

The last two sentences matter. Without "do not suggest values", the
interview turns into Claude proposing and you agreeing, and you end up
with its choices. Without "nothing else", it may also start on code.

Expect fifteen to thirty questions. Answer "not in this version" freely:
it goes into *Later*.

When the spec is written, read all of it. Then ask a second session,
started fresh, to look for gaps:

```text
Read @spec.md. List anything that is ambiguous, contradictory or
missing for someone who has to implement it. Do not change the file.
```

A fresh session has not seen the interview, so it reads the spec the
way the implementer will: with no memory of what you meant.

## Spec, plan, prompt

The three work at different sizes:

| | Covers | Lives in | Written |
|---|---|---|---|
| Spec | The version | `spec.md` in the repository | Once, updated when decisions change |
| Plan | One feature or change | The session | Per task, in plan mode |
| Prompt | One step | The session | Every time |

A prompt can point at the spec: "Implement the *Create* section of
@spec.md." The plan then follows the spec, and you review the plan
against it.

## More on this chapter

One page goes deeper, with more examples and homework:

- [11a A plan, line by line](11a-a-plan-line-by-line.html)

## Homework

::: homework
### Problem 1 — Review a plan

`exercises/11/homework/01-plan.txt` is a plan Claude wrote for "let
users download a snippet as a file". Find three problems with it.

### Problem 2 — Criteria

`exercises/11/homework/02-criteria.txt` lists six weak acceptance
criteria for Snipbox v1. Rewrite each one so that it can be checked by a
command or one browser action.

### Problem 3 — Out of scope

Write the *Later* section for Snipbox v1: at least five features that
someone could reasonably expect from a snippet app and that v1 does not
have. For each, one sentence on why it waits.

### Challenge — The gap finder

Run the gap-finder prompt from this chapter on a spec or design document
from your own work (or on `exercises/11/homework/04-short-spec.md`).
How many of the gaps would have turned into a question during
implementation, and how many into a silent guess?
:::

Stuck or finished? Open the
[homework solutions page](11-plan-mode-and-specs-solutions.html).
