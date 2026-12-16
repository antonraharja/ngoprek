# 15. Scaffolding the project

Part 3 ended with three files and no code: `spec.md`, `CLAUDE.md` and
`.claude/settings.json`. This chapter turns them into a program that
starts, checks its flags, opens the database and answers one request.
That first version is the **skeleton**. It has no features, but every
later feature is added to it, so its layout matters more than its size.

The skeleton is also the first time Claude writes code for Snipbox.
This chapter goes through that first prompt slowly: plan first, read
the plan, let Claude write, then check the result with your own eyes
and commands before the first commit.

## Where you start

The repository from the Part 2 project has a `readme.md`, a
`.gitignore` and one commit. The Part 3 project added the spec and the
project rules. Before you open a session, check that all of it is there
and committed:

```bash
cd snipbox
git status
ls -a
```

`git status` should say the working tree is clean. If `spec.md` or
`CLAUDE.md` are not committed yet, commit them now. Every change in
this part is reviewed as a diff against the last commit, and a diff
that mixes the spec with generated code is hard to read.

The reference copies of the three files are in
`projects/02-snipbox-spec/finished/` (the settings file is in
`dot-claude/` there; in your repository it is `.claude/settings.json`).
The `CLAUDE.md` names the commands (`go vet ./...`, `go test ./...`,
`go run . -addr localhost:4000 -db snipbox.db`), the layout (one
package `main` with `main.go`, `store.go`, `handlers.go`, templates and
static files embedded) and the rules: no dependencies besides the
standard library and `modernc.org/sqlite`, no default values for
configuration, no CDN, `html/template` only, SQL with `?` parameters.
Claude loads it at the start of every session, so the prompts in this
part do not repeat these rules.

## The Go module

The module file is small enough to create yourself:

```bash
go mod init example.com/snipbox
```

    go: creating new go.mod: module example.com/snipbox

`go.mod` now holds the module path and a `go` line with the version of
your Go toolchain, for example:

    module example.com/snipbox

    go 1.26.8

The `go` line is the minimum version needed to build the module. The
reference copies in this book use `go 1.26.0`, so that any Go 1.26
release can build them. To match them:

```bash
go mod edit -go=1.26.0
```

Doing this by hand is not a rule. It is a step with exactly one correct
result, and typing it is faster than describing it. Keep prompts for
work where Claude has to read, decide or write more than a line.

## Asking for a plan

Start a session in the repository and switch to plan mode with
Shift+Tab, or start with `claude --permission-mode plan`. Then:

```text
Create the Snipbox skeleton described in spec.md, and nothing else yet:

- main.go: the -addr and -db flags, exactly as in the spec's
  Configuration section, then open the store and start the server.
- store.go: OpenStore(path) that opens the SQLite file with
  modernc.org/sqlite and creates the snippets table from the spec.
  Close and Ping methods. No other queries yet.
- The router with one route, GET /healthz, as the spec describes.

No templates, no snippet handlers, no tests yet. Done when go vet ./...
passes, go run . with no flags exits with status 2, and /healthz
answers ok.
```

The prompt names the files, says what each one contains, and says what
is *not* wanted yet. Without the last part, a prompt that mentions
`spec.md` invites Claude to build the whole spec in one go: two
thousand lines in one diff, which nobody reviews properly.

Claude reads `spec.md`, `CLAUDE.md` and the empty `go.mod`, then shows a
plan. A shortened example:

```text
Plan: Snipbox skeleton

1. go get modernc.org/sqlite (the only allowed dependency).
2. main.go
   - flag.String for -addr and -db, both with "" as the value and
     "(required)" in the usage text.
   - If either is empty: print "snipbox: -addr and -db are required"
     to stderr, flag.Usage(), os.Exit(2).
   - OpenStore(*dbPath), newApp(store), http.Server{Addr, Handler},
     log the address, ListenAndServe.
3. store.go
   - Store{db *sql.DB}; OpenStore opens "file:<path>?_pragma=..." with
     busy_timeout and WAL, SetMaxOpenConns(1), executes the schema
     with CREATE TABLE IF NOT EXISTS snippets (id, title, body, created).
4. app.go
   - app{store}; routes() returns a ServeMux with "GET /healthz";
     healthz pings the store, writes "ok\n" as text/plain, or 500.
5. Check: go vet ./..., go run . (expect exit 2), run with
   -addr localhost:4000 -db snipbox.db and curl /healthz.
```

## Reading the plan

Read it against the prompt and the spec, line by line. Four questions
cover most plans:

- **Does it follow the spec?** The flags have no default values, the
  exit status is 2, the table has the four columns from the spec's Data
  section. Yes.
- **Did it add anything?** A plan that says "default to :8080 when -addr
  is empty" breaks the spec and the no-defaults rule. This one does not.
  An extra `app.go` file is not in the spec's layout. It is a small,
  reasonable addition (the router and the handlers' shared state), but
  it is a decision, so make it yours: accept it, or ask for the router
  in `main.go`.
- **Do you understand every line?** `SetMaxOpenConns(1)` may be new to
  you. Ask before you approve:

  ```text
  Why SetMaxOpenConns(1)? What breaks without it?
  ```

  The answer, in short: SQLite allows one writer at a time, and an
  in-memory database (`:memory:`, used by the tests later) exists only
  inside the connection that created it. A second connection would see
  an empty database.
- **How will it be checked?** Step 5 lists the commands. You will run
  them yourself too.

When the plan is right, approve it. Choose the option that asks you to
approve each edit if you want to see every file as it is written; with
a plan this small, accepting edits automatically is also fine, because
you read the whole diff before committing anyway.

::: try-this
Before approving, reply with "Change step 4: put the router and the
health handler in main.go, no app.go". Read the new plan. Then decide
which layout you prefer, and say so. A plan is a draft you edit, not an
offer you accept or reject as a whole.
:::

## What appeared

After the edits, Claude runs the checks it promised, and reports. Do
not take the report as the result. Look at the repository:

```bash
git status --short
```

    ?? .gitignore
    ?? app.go
    ?? go.mod
    ?? go.sum
    ?? main.go
    ?? store.go

(Your `.gitignore` is already committed if you did the Part 2 project;
this listing comes from a fresh repository.) Six files, all expected.
`go.sum` appeared because Claude ran `go get` or `go mod tidy`; it holds
the checksums of every module in the build and is committed together
with `go.mod`.

If you had run `go vet` before the dependency was added, you would have
seen:

    store.go:7:2: no required module provides package modernc.org/sqlite; to add it:
    	go get modernc.org/sqlite

That is why the plan starts with `go get`. After `go mod tidy`:

    go: finding module for package modernc.org/sqlite
    go: found modernc.org/sqlite in modernc.org/sqlite v1.64.0

Now check the skeleton yourself. First the flags:

```bash
go vet ./...
go run .
```

`go vet` prints nothing when it finds nothing. `go run .` without flags:

    snipbox: -addr and -db are required
    Usage of /tmp/go-build3624286791/b001/exe/snipbox:
      -addr string
        	listen address, for example localhost:4000 (required)
      -db string
        	path of the SQLite database file (required)
    exit status 2

The `Usage of` line names the temporary binary that `go run` built; a
binary built with `go build` shows its own name there. `exit status 2`
is `go run` reporting the program's exit status.

Then the server. Start it in one terminal:

```bash
go run . -addr localhost:4000 -db snipbox.db
```

    2026/12/16 12:01:39 listening on localhost:4000

and send requests from a second one:

```bash
curl -i localhost:4000/healthz
curl -s -o /dev/null -w "%{http_code}\n" localhost:4000/
```

    HTTP/1.1 200 OK
    Content-Type: text/plain; charset=utf-8
    Date: Wed, 16 Dec 2026 05:01:40 GMT
    Content-Length: 3

    ok
    404

`/` answers 404 because the skeleton has no home page yet. That is
correct for this step. Stop the server with Ctrl+C and look at the
database the program created:

```bash
ls
sqlite3 snipbox.db .schema
```

    app.go
    go.mod
    go.sum
    main.go
    snipbox.db
    snipbox.db-shm
    snipbox.db-wal
    store.go
    CREATE TABLE snippets (
    	id      INTEGER PRIMARY KEY,
    	title   TEXT NOT NULL,
    	body    TEXT NOT NULL,
    	created TEXT NOT NULL
    );

The `-shm` and `-wal` files belong to SQLite's write-ahead log, the
`journal_mode(WAL)` in the connection string. They are part of the
database while it is open. The `.gitignore` from Part 2 already
excludes `*.db`, `*.db-shm` and `*.db-wal`; if yours does not, fix it
before the first `git add`.

::: note
The `sqlite3` command-line program is optional (Chapter 02). Snipbox
does not need it; it uses the SQLite engine compiled into
`modernc.org/sqlite`. Without `sqlite3`, ask Claude to show the schema
with a short Go program, or skip this check.
:::

## Reading the code

The diff is about 130 lines of Go. Read all of it before the commit.
This is the code every later feature builds on, and it is the last
time it is this short.

```bash
git diff        # nothing: all files are new and untracked
git add .
git diff --staged
```

For new files `git diff` shows nothing, because Git compares with the
index, and untracked files are not in it. `git add` followed by
`git diff --staged` shows everything that the commit will contain.

Things to look for in a skeleton:

- **Errors**: every `err` is checked. `OpenStore` closes the database if
  the schema fails, so a failed start does not leak a connection.
- **Exit paths**: a missing flag exits with 2 before anything is
  opened. A database error stops the program with `log.Fatal`, which
  prints the error and exits with status 1.
- **The data layer**: the schema text matches the spec's table.
- **Nothing extra**: no unrequested routes, no helper packages, no
  configuration file, no environment variables.

The complete skeleton is in `exercises/15/skeleton/`
([main.go](../exercises/15/skeleton/main.go),
[store.go](../exercises/15/skeleton/store.go),
[app.go](../exercises/15/skeleton/app.go)). Yours does not have to be
identical. Compare the behaviour, not the wording.

## The first commit

When the diff is right, commit. You can type the command, or ask:

```text
Commit this with a message that says what the skeleton does.
```

The project settings from Part 3 put `git commit` in the `ask` list, so
Claude shows the command and waits for you. The result in the
reference repository:

```bash
git log --oneline
git show --stat --format= HEAD
```

    fb84777 Add server skeleton with required flags and /healthz
     .gitignore |  5 +++++
     app.go     | 31 +++++++++++++++++++++++++++++++
     go.mod     | 17 +++++++++++++++++
     go.sum     | 50 ++++++++++++++++++++++++++++++++++++++++++++++++++
     main.go    | 33 +++++++++++++++++++++++++++++++++
     store.go   | 45 +++++++++++++++++++++++++++++++++++++++++++++
     6 files changed, 181 insertions(+)

From now on, every step in this part ends the same way: checks pass,
the diff is read, one commit. [Chapter 19](19-small-steps.html) turns
this into a routine.

## When the scaffold goes wrong

Three things happen often with a first prompt, and each has a fix
that is cheaper than arguing with the result:

- **Too much code.** Claude built templates and handlers too. Do not
  try to review it. Reject the edits, or `git restore .` and
  `git clean -n` (then `-f`) after checking the list, and send a
  narrower prompt that says what not to build.
- **A different layout.** Claude used `cmd/snipbox/` and `internal/`
  directories. That is a common Go layout, and it is not the one in
  `CLAUDE.md`. Ask why. If the answer is "it is standard", point to
  `CLAUDE.md`. If it is a real reason, decide, and update `CLAUDE.md`
  so the next session does not ask again.
- **A made-up value.** `-addr` defaults to `:8080`. The no-defaults
  rule exists in `CLAUDE.md` for this. Ask Claude to remove it and to
  check the other flags for the same problem.

In each case, fix the cause too: a prompt that was too open, or a rule
missing from `CLAUDE.md`.

## Homework

Files are in `exercises/15/homework/`.

::: homework
### Problem 1 — Review a plan

`exercises/15/homework/01-plan.txt` is a plan for the skeleton that
Claude could have written. Find at least four places where it does not
follow the spec, `CLAUDE.md` or the prompt in this chapter.

### Problem 2 — A skeleton with problems

`exercises/15/homework/02-main.go` is a `main.go` for the skeleton.
It compiles. List what is wrong with it compared with the spec, and
write the prompt you would send to have it fixed.

### Problem 3 — Your checklist

Write a checklist of commands and checks to run after any scaffolding
prompt, before the first commit. At least six items. Each item must be
something you can do in under a minute.

### Challenge — A bad path

Run the skeleton with `-db` pointing into a directory that does not
exist, for example `-db missing/snipbox.db`. What happens, and where
does the message come from? Is the behaviour acceptable for v1? Write
down your answer before you ask Claude.
:::

Stuck or finished? Open the
[homework solutions page](15-scaffolding-solutions.html).
