# Part 5 project: Snipbox v2

This project turns Snipbox v1 into v2: a review of v1, a refactor with
tests first, user accounts with public and private snippets, delete,
pagination, interface fixes, and a measurement of the home page query.
The chapters of Part 5 showed each piece once. Here you do all of them in
one repository, in small reviewed commits.

## What to build

The app described in `projects/04-snipbox-v2/finished/spec.md`:

- Everything in v1, with the changes the spec lists.
- Register, log in, log out. bcrypt for passwords; sessions in SQLite,
  with only a hash of the token stored; an `HttpOnly`, `SameSite=Lax`
  cookie; a `-secure-cookies` flag.
- Every snippet has an owner. Private snippets are visible only to their
  owner; anyone else gets 404, on the page and on `/raw`.
- Owners can delete their snippets.
- 20 snippets per page with Newer and Older links.
- The acceptance criteria 14 to 19 of the spec, and the v1 criteria as
  amended.

## Files

In `projects/04-snipbox-v2/`:

- [`prompts.txt`](../projects/04-snipbox-v2/prompts.txt): fifteen steps,
  with the commands you run yourself marked `(you)`.
- `starter/`: a [`readme.md`](../projects/04-snipbox-v2/starter/readme.md)
  that sets up a repository from the reference v1, if you do not have
  your own from Part 4.
- `finished/`: the reference Snipbox v2, with its `spec.md`, `CLAUDE.md`
  and [`readme.md`](../projects/04-snipbox-v2/finished/readme.md). The
  spec has the decisions from the interview in
  [Chapter 22](22-adding-accounts.html), the new acceptance criteria and
  a list of what is deliberately not in v2. `CLAUDE.md` has new rules
  for visibility, ownership, passwords and sessions.

## Steps

1. Start from a clean v1.
2. Review v1 and fix the findings you accept, test first
   ([Chapter 20](20-reviewing-code.html)).
3. Tests before refactoring; then at most one refactor you think v1
   needs ([Chapter 21](21-refactoring.html)).
4. The interview, written into the spec, committed on its own
   ([Chapter 22](22-adding-accounts.html)).
5. The plan, cut into commits.
6. to 10. One commit of the plan per step, each reviewed before the next.
11. The tests the plan missed.
12. Pagination.
13. The interface audit and the fixes you pick
    ([Chapter 23](23-the-interface.html)).
14. The measurement, and a decision on the home page query
    ([Chapter 24](24-performance.html)).
15. An acceptance check against the spec.

## Rules for this project

- **The spec first.** A decision made during the work (a limit, a
  status code, a default) goes into `spec.md` in its own commit before
  the code that depends on it.
- **No hardening yet.** Cross-site request protection, rate limits,
  timeouts, security headers and security logging are listed under
  "Not in v2". If Claude adds one as part of another step, take it out
  of that diff. Part 6 adds them on purpose, with tests.
- **Security code gets its test in the same commit.** Each commit of the
  accounts plan adds the tests for what it adds. The visibility rule is
  tested for both the page and `/raw`, for a visitor and for another
  user.
- **Measure before you optimize.** No index, cache or query rewrite
  without numbers from before and after.

## Hints

- The order of steps 6 to 10 matters less than their size. If a commit
  of the plan comes out at more than a few hundred lines, ask Claude to
  split it before you review it.
- Logout is where a common mistake hides: deleting the cookie in the
  browser but leaving the session in the database. Test it with an old
  cookie (Chapter 22, Problem 1).
- Run one manual check per commit with `curl` and a cookie file per user
  (`-c ana.jar`, `-b ana.jar`). It catches what the tests do not cover,
  and it shows the actual headers.
- For step 14, run the benchmark on a copy, never with `-db snipbox.db`.
  The benchmark seeds its own database in a temp directory.
- An existing v1 database file does not open with v2. Start the server
  with a new file name, or migrate (Chapter 22, Challenge).

## What you cannot use yet

Nothing from Part 6: no `http.CrossOriginProtection`, no rate limiter,
no `log/slog`, no security headers. v2 is correct for honest users on a
team network, and its spec says so.

## Done?

```bash
go vet ./...
go test -race ./...         # or go test ./... without a C compiler
git log --oneline --graph
```

Then compare with the reference, behaviour first. Start both on new
database files, create the same users and snippets with `curl`, and
check the acceptance criteria. Your code will differ from `finished/`;
the status codes, the cookie and the visibility rules should not.

Look at your history. Each commit should have one purpose, the spec
change should come before the code, and no commit should mix a
refactor with a feature.

Continue with [Chapter 25](25-stability-scan.html), which starts Part 6
by scanning the app for stability problems.
