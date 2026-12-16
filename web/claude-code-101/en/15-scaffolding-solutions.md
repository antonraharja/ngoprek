# 15. Scaffolding the project — Homework solutions

The files for these problems are in `exercises/15/homework/`. Compare
every answer with `spec.md` and `CLAUDE.md` from
`projects/02-snipbox-spec/finished/`: those two files are the measure,
not what looks reasonable.

## Problem 1 — Review a plan

**Problem.** Find at least four places where the plan in
`exercises/15/homework/01-plan.txt` does not follow the spec,
`CLAUDE.md` or the prompt.

**How to think about it.** Go through the plan step by step and hold
each step against three documents: the prompt (what was asked now),
the spec (what the app must do), `CLAUDE.md` (how the project works).

**Worked solution.** The plan has more than four problems:

1. **A second dependency.** `github.com/joho/godotenv` is not allowed:
   `CLAUDE.md` permits the standard library and `modernc.org/sqlite`
   only, and asks for permission before any other module.
2. **Configuration from a `.env` file.** The spec says command-line
   flags only. Environment variables were never mentioned.
3. **Default values.** `":8080"` and `"snipbox.db"` are made-up
   defaults. The spec says both flags are required, with no defaults,
   and exit status 2 when one is missing. The plan has no exit path
   at all.
4. **The schema.** No `NOT NULL`, and `created_at INTEGER` where the
   spec's Data section says `created TEXT NOT NULL` in UTC
   `YYYY-MM-DD HH:MM:SS`. No `IF NOT EXISTS`, so the second start fails
   with "table snippets already exists".
5. **The health check.** The spec says `ok` and a newline as
   `text/plain`, not JSON.
6. **A home page.** The prompt said no templates and no other routes.
7. **A CDN.** `CLAUDE.md` forbids loading anything from a CDN, and the
   spec says pages load no file from another host.
8. **The check.** `go build` alone does not check what the prompt
   asked for: `go vet`, exit status 2 without flags, and `/healthz`.

**Common mistakes.** Stopping after four. In a real review, the first
problems you find are the obvious ones; the schema details (6 and 4)
are the ones that cost time later, when data already exists in the
wrong format.

**What to send.** Do not fix this plan point by point. It disagrees
with the project on too many things, which usually means `CLAUDE.md`
or the spec was not read. Ask: "Which files did you read before
writing this plan?" and start again with the prompt from the chapter.

## Problem 2 — A skeleton with problems

**Problem.** List what is wrong with `exercises/15/homework/02-main.go`
and write the prompt to fix it.

**How to think about it.** Compile it, then run it the ways the spec
describes: without flags, with flags, and with a bad database path.
The file compiles and `go vet` passes, so the problems are in
behaviour, not syntax.

**Worked solution.** Running it without any flags does not exit. It
starts:

    2026/12/16 12:05:24 listening on localhost:4000

and `/healthz` answers `ok`. With `-db` empty, SQLite opens a private
temporary database that is deleted when the connection closes: the
server runs, and every snippet saved would be lost at the next restart,
with no error anywhere.

With a path that cannot be opened (`-db missing/x.db`), it logs the
error, starts anyway, and crashes on the first request:

    2026/12/16 12:07:41 could not open database: apply schema: unable to open database file (14)
    2026/12/16 12:07:41 listening on localhost:4105
    2026/12/16 12:07:42 http: panic serving 127.0.0.1:36502: runtime error: invalid memory address or nil pointer dereference

The list:

1. `-addr` has a default (`localhost:4000`). The spec says required,
   no default.
2. `-db` has no check for an empty value. Both flags must be checked,
   with the usage printed to stderr and exit status 2.
3. The error from `OpenStore` is logged, and the program continues
   with a nil store. It must stop.
4. The usage texts do not say "(required)".
5. The error from `ListenAndServe` is ignored. If the port is taken,
   the program exits silently with status 0.
6. `defer store.Close()` is missing. With `log.Fatal` at the end it
   would not run anyway (`log.Fatal` calls `os.Exit`, which skips
   deferred calls), so this one is minor; mention it, do not argue it.

A prompt that fixes it:

```text
main.go does not follow the Configuration section of spec.md:
- -addr has a default; both flags must be required with no default,
  and an empty value prints the usage to stderr and exits with 2.
- An OpenStore error is only logged; the program must stop with the
  error.
- The ListenAndServe error is ignored.
Fix these three in main.go only. Then run go vet ./..., go run . with
no flags (expect exit status 2), and go run . -addr localhost:4000
-db missing/x.db (expect an error and a non-zero exit).
```

The prompt names the source of truth (the spec section), lists the
problems, limits the change to one file and says how it will be
checked.

## Problem 3 — Your checklist

**Problem.** A checklist to run after a scaffolding prompt.

**Worked solution.** One possible list:

1. `git status --short`: only the files the plan named. Nothing
   outside the repository, no binaries, no `.db` files staged.
2. `go.mod`: the module path and `go` line you expect, and only the
   allowed dependencies in `require`.
3. `go vet ./...` prints nothing.
4. `go build ./...` succeeds.
5. Run with no flags: usage on stderr, exit status 2.
6. Run with valid flags: the start-up log line, `curl` on `/healthz`
   gives `ok`.
7. Run with a bad `-db` path: an error and a non-zero exit, no
   server.
8. `sqlite3 snipbox.db .schema` (if installed) matches the spec's
   Data section.
9. `git add .` then `git diff --staged`: every line read.
10. `grep -rn "http" --include=*.go .` (or a look through the code):
    no URLs of other hosts, no CDN.

**Common mistakes.** Items that need judgement ("code is clean") are
not checklist items. A checklist item has a command or one thing to
look at, and a clear pass or fail.

## Challenge — A bad path

**Problem.** Run the skeleton with `-db missing/snipbox.db`.

**Worked solution.**

```bash
go run . -addr localhost:4000 -db missing/snipbox.db
```

    2026/12/16 12:05:10 apply schema: unable to open database file (14)
    exit status 1

The message comes from `OpenStore`, but from the schema step, not from
`sql.Open`. `sql.Open` does not connect: it only checks its arguments
and prepares a pool. The first statement that needs a connection is the
`db.Exec(schema)`, and that is where SQLite finds that the directory
does not exist. `(14)` is SQLite's result code `SQLITE_CANTOPEN`. The
`log.Fatal` in `main` prints the error and exits with status 1.

The behaviour is acceptable for v1: the program stops before serving
anything, with a message that names the problem. The wording
("apply schema") points at the wrong step, though. If you want it
clearer, the change is one call: `db.Ping()` right after `sql.Open`,
with its own message ("open database: ..."). That is a reasonable
small prompt, and also a reasonable thing to leave as it is. Either
way, decide it yourself, and do not let it ride along unnoticed in a
larger change.
