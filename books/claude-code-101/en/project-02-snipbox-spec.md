# Part 3 mini-project: The Snipbox spec

Before Claude writes any Snipbox code, three files decide what it will
write: the spec, `CLAUDE.md` and the project settings. This project
produces all three. Part 4 starts from them.

## What to build

In a new, empty git repository for Snipbox (Part 2 showed how to make
one):

1. **`spec.md`**, written with Claude interviewing you
   ([Chapter 11](11-plan-mode-and-specs.html)), with the sections
   Purpose, Users and scope, Behaviour, Data, Technology, Configuration,
   Acceptance criteria and Later. It describes version 1:
   - snippets with a title, a body and a created time; no accounts;
   - a home page with the newest 50 snippets and a search field `q`;
   - a form to create a snippet, a page to view one, and a raw view as
     plain text;
   - a health check at `/healthz`;
   - Go with `net/http`, `html/template` and `embed`, SQLite through
     `modernc.org/sqlite`, nothing else;
   - the flags `-addr` and `-db`, both required, with no defaults.
2. **`CLAUDE.md`**, under 50 lines, that imports the spec and adds the
   commands and rules ([Chapter 12](12-claude-md-and-memory.html)).
3. **`.claude/settings.json`** with the permissions for the project
   ([Chapter 14](14-permissions-and-settings.html)).
4. A `.gitignore` line for `.claude/settings.local.json`,
   `CLAUDE.local.md` and `*.db`.

Then commit the four files. This is the first commit of Snipbox.

## Files

In `projects/02-snipbox-spec/`:

- `projects/02-snipbox-spec/starter/spec-outline.md`: the empty sections
  of the spec. Copy it into your repository.
- `projects/02-snipbox-spec/starter/prompts.txt`: the four prompts, in
  order.
- `projects/02-snipbox-spec/finished/`: the result this book uses:
  `spec.md`, `CLAUDE.md`, `prompts.txt`, and `dot-claude/settings.json`,
  which goes in your repository as `.claude/settings.json`. Look at
  them after you have written yours.

## Steps

1. Copy `spec-outline.md` into the repository and start a session there.
2. Run prompt 1. Answer the questions. When you have not decided
   something, say so and decide it now, or put it under Later. Do not
   let Claude decide for you.
3. Read `spec.md` from start to end.
4. `/clear`, then run prompt 2 in the fresh session. Fix the gaps it
   finds, by editing the file yourself or with a prompt.
5. Run prompt 3 for `CLAUDE.md`. Delete every line that says something
   the spec or the code already says.
6. Run prompt 4 for the settings. Approve the `python3 -m json.tool`
   check, or run it yourself.
7. Add the `.gitignore` lines, review `git status` and `git diff
   --staged`, and commit.

## Hints

- Write acceptance criteria as requests and results. "`GET /?q=100%25`
  lists `100% done` and not `1000 done`" can become a test in
  [Chapter 18](18-tests.html). "Search works" cannot.
- Every number in the spec (50 snippets, 100 characters, 20000
  characters) should be one you chose. If the interview proposed one,
  check that you agree.
- The *Later* section is as important as the rest. Accounts, private
  snippets, deleting, pagination, expiry and highlighting all belong
  there for v1.
- Keep `CLAUDE.md` short. It is loaded in every session of Parts 4 to 7.

## What you cannot use yet

There is no code yet, so there is nothing to run. `go mod init` and the
first files come in [Chapter 15](15-scaffolding.html). The settings file
already allows `go build` and `go test` so that Part 4 starts without
prompts for them.

## Done?

Start a fresh session in the repository and ask:

```text
Without reading any other file: what are the required flags of Snipbox,
which libraries may you use, and is deleting a snippet part of v1?
```

If the answers are right (`-addr` and `-db` with no defaults; the
standard library and `modernc.org/sqlite`; no, deleting is under Later),
`CLAUDE.md` and the spec were loaded and say what they should. Continue
with [Chapter 15](15-scaffolding.html).
