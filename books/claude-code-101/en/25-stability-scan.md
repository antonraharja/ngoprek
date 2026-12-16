# 25. A stability scan

Part 6 starts with a version of Snipbox that you did not review. A
colleague, or an earlier you in a hurry, spent a weekend adding features
with Claude and accepted every change because the app still started.
The code is in `projects/05-snipbox-audit/starter/`. It builds, `go vet`
is quiet, and the tests pass. This part finds out what is wrong with it.

The weekend added six features:

- search matches are highlighted in the list;
- the list can be sorted (`?sort=newest`, `oldest`, `title`);
- `/snippets/{id}/raw` got its own handler "for curl and scripts";
- after login, the app returns to the page that asked for it (`?next=`);
- each snippet page shows a view count;
- a chat webhook is called when a snippet is saved, a JSON export for a
  backup script, and a debug page with the configuration.

This chapter looks for **stability** problems: things that crash the
server, hang it, leak resources, or give wrong results under load.
Chapter 26 looks for security problems. The two overlap, and a list of
findings will have both.

## Set up the starter

Part 6 works in a Git repository with the history the weekend left
behind: branch `main` holds v2, and branch `weekend` holds the weekend
changes in one commit. `exercises/25/setup-audit-repo.sh` builds it. Give
it the folder where you unpacked the book files and a new folder for the
repository:

```bash
bash exercises/25/setup-audit-repo.sh . ~/snipbox-audit
```

Output:

    6dbcb32 Snipbox v2: accounts, private snippets, pagination
    9df1b7c Weekend: search highlight, sort, export, debug page, notifications, view counter

The script also creates a bare repository next to it
(`~/snipbox-audit.origin.git`) and pushes `main` there as `origin`. It
stands in for GitHub: Chapter 26 needs a remote. Commit hashes differ on
every run. Then:

```bash
cd ~/snipbox-audit
git status
```

    On branch weekend
    nothing to commit, working tree clean

Every fix in Chapter 28 becomes a commit on this branch.

## Tools first, Claude second

Start with the tools that give the same answer on every run. They are
fast, they do not use your plan's usage, and a finding from them needs no
argument.

### go vet

`go vet` ships with Go. It reports code that compiles but is almost
certainly wrong: a `Printf` with the wrong number of arguments, a copied
mutex, an unreachable `return`.

```bash
go vet ./...
```

On the starter it prints nothing and exits with 0. That is normal for
code written by a model: the obvious mistakes `vet` catches are the ones
models rarely make.

### staticcheck

`staticcheck` runs a larger set of checks: unused code, deprecated calls,
suspicious comparisons, simplifications. Install it with `go install`,
which puts the binary in `$(go env GOPATH)/bin` (add that folder to your
`PATH` if `staticcheck` is not found):

```bash
go install honnef.co/go/tools/cmd/staticcheck@latest
staticcheck -version
```

Output:

    staticcheck 2026.2.2 (0.8.2)

```bash
staticcheck ./...
```

Again nothing, exit code 0. Note what this means: the code is tidy. It
says nothing about whether it is correct.

### govulncheck

`govulncheck` compares the code against the Go vulnerability database,
and reports only vulnerabilities in functions your code can reach.

```bash
go install golang.org/x/vuln/cmd/govulncheck@latest
govulncheck ./...
```

With Go 1.26.8, the end of the output is:

    Your code is affected by 18 vulnerabilities from the Go standard library.
    This scan also found 2 vulnerabilities in packages you import and 0
    vulnerabilities in modules you require, but your code doesn't appear to call
    these vulnerabilities.
    Use '-show verbose' for more details.

and the exit code is 3. Above that summary, each entry names the
vulnerability, where it was fixed, and a trace from your code to it:

    Vulnerability #2: GO-2026-7051
        Excessive CPU consumption in IDNA processing in net/http
      More info: https://pkg.go.dev/vuln/GO-2026-7051
      Standard library
        Found in: net/http@go1.26.8
        Fixed in: net/http@go1.26.12
        Example traces found:
          #1: extras.go:47:11: snipbox.app.notify calls http.Post, which eventually calls http.Request.write

These are not bugs in Snipbox. They are in the Go version that built it.
The fix is a newer Go, which Chapter 27 does. Your output will differ:
the database grows every week, and your Go version may be newer.

### The race detector

The last tool is the one that finds something in the starter:

```bash
go test ./...
```

    ok  	example.com/snipbox	0.304s

```bash
go test -race ./...
```

The output starts with:

    ==================
    WARNING: DATA RACE
    Read at 0x00c000588150 by goroutine 124:
      runtime.mapaccess1_fast64()
          /usr/lib/go-1.26/src/internal/runtime/maps/runtime_fast64.go:15 +0x0
      example.com/snipbox.(*app).viewSnippet()
          /home/ana/snipbox-audit/handlers.go:143 +0x174
    ...
    Previous write at 0x00c000588150 by goroutine 55:
      runtime.mapassign_fast64()
          /usr/lib/go-1.26/src/internal/runtime/maps/runtime_fast64.go:196 +0x0
      example.com/snipbox.(*app).viewSnippet()
          /home/ana/snipbox-audit/handlers.go:143 +0x1b3

and the test `TestViewCounter` fails. Line 143 is the view counter:

```go
a.views[sn.ID]++
```

`a.views` is a plain map shared by all requests, and every request runs
in its own goroutine. Two requests for a snippet page at the same moment
write to the map at the same time. In Go that is not just a wrong count:
the runtime can stop the whole process with
`fatal error: concurrent map writes`.

Without `-race` the test passes, which is how the race got in. The race
detector only sees races that happen while it runs, so it needs tests
that exercise concurrent requests. `TestViewCounter` does: it sends
twenty requests at once.

::: try-this
Run `go test -race -run TestViewCounter -count=5 ./...` in the starter.
Then run it without `-race`. Count how many of the runs fail in each
case.
:::

## Asking Claude to scan

The tools are done. What they cannot see is behaviour: a call that can
hang forever, an error dropped on the floor, a goroutine nobody waits
for. Reading for these is work that Claude does well, because it can read
every file and keep a checklist.

Start a session in the starter folder. Use plan mode (Chapter 11), so the
scan reads and reports and edits nothing:

```text
Scan this Go web app for stability problems. Do not change any file.

Look for:
- errors that are ignored or only partly handled
- network calls, server settings or database calls without a timeout
- goroutines that can block forever or are never waited for
- shared state written from several goroutines
- input whose size is not limited
- code that can panic on user input (index out of range, nil pointer)
- resources that are never closed (response bodies, rows, files)

For each problem give: file:line, what goes wrong, under which input or
load, and how I can reproduce it. Mark anything you are not sure about
as "unconfirmed". Do not report style issues.
```

The last two lines matter. Without them, a scan comes back with twenty
items, half of them about naming and comments, and the real problems are
hard to find among them. Asking for a reproduction for every finding
makes the model check its own claim, and gives you a way to check it.

A reply has this shape (shortened; the wording differs on every run):

```text
1. handlers.go:143 - concurrent writes to a.views (map). Reproduce:
   go test -race -run TestViewCounter.
2. extras.go:47 - http.Post uses http.DefaultClient, which has no
   timeout; the error is ignored and res.Body is never closed. A
   webhook that accepts the connection and never answers keeps one
   goroutine and one connection per saved snippet.
3. main.go:90 - http.Server has no ReadHeaderTimeout, ReadTimeout,
   WriteTimeout or IdleTimeout. A client that sends half a request
   keeps the connection open forever.
4. main.go:92 - no graceful shutdown; SIGTERM ends in-flight requests.
5. handlers.go:79 - r.ParseForm without http.MaxBytesReader: the body
   size is not limited. (unconfirmed: net/http may apply a limit)
...
```

## Turn the reply into a findings list

A reply in a terminal is gone after `/clear`. Ask Claude to write the
findings to a file, in a fixed format, and keep the file in the
repository while you work through it:

```text
Write the findings to findings.md as a table: number, title, file:line,
category (stability or security), severity (critical, high, medium,
low), status (unverified). Below the table, one section per finding with
the reproduction.
```

The **status** column is the point of this step. Every finding starts as
`unverified`. It becomes `confirmed` only after you reproduced it, or
`rejected` when it turns out to be wrong. Chapter 28 fixes only confirmed
findings.

## Verify every finding yourself

A scan by a model is a list of claims. Some are right, some are half
right, and some are wrong in a convincing way. Before you spend a prompt
on a fix, run the reproduction.

**Finding 1, the race**, is confirmed by the failing test above.

**Finding 2, the webhook.** You need a server that accepts a connection
and never answers. `exercises/25/blackhole.py` is one:

```bash
python3 exercises/25/blackhole.py 9999 &
SNIPBOX_WEBHOOK_URL=http://localhost:9999/hook go run . -addr localhost:4000 -db snipbox.db
```

Register, save five snippets, and count the open connections to port
9999 (on Linux, `ss`; on macOS, `netstat -an | grep 9999`):

```bash
ss -tn state established '( dport = :9999 )' | tail -n +2 | wc -l
```

    5

Thirty seconds later the answer is still `5`, and it never goes down. One
goroutine and one connection leak per snippet. Confirmed.

**Finding 3, no server timeouts.** `exercises/25/slowheader.py` opens a
connection, sends the first two lines of a request, and waits:

```bash
python3 exercises/25/slowheader.py 4000 30
```

    still open after 30s

Each such connection holds a goroutine and a file descriptor for as long
as the client likes. Enough of them, from a script on one laptop, use up
what the server can open. The same script against the finished version, which sets
`ReadHeaderTimeout: 5 * time.Second`:

    closed by server after 5.0s: b''

Confirmed.

**Finding 5, body size.** The claim was marked unconfirmed, and that was
right to do. Send a body of 11 MB:

```bash
head -c 11000000 /dev/zero | tr '\0' 'a' > big.txt
curl -s -b jar -w '%{http_code}\n' -o /dev/null \
  --data-urlencode "title=big" --data-urlencode "body@big.txt" \
  localhost:4000/snippets
```

    400

`ParseForm` reads at most 10 MB of a URL-encoded body, then gives up
with an error. So the body is limited, only much higher than a snippet
needs (`maxBody` is 20000 characters). The finding becomes: "the limit is
10 MB, it should be a few tens of KB". Severity low. This is the common
shape of a half-right finding: the mechanism is real, the consequence is
smaller than claimed.

::: note
When a finding depends on what a library does, ask for the source:
"show me where net/http limits the form size". Claude can read the
standard library in your Go installation (`go env GOROOT`). If it cannot
point to the code, the claim is a guess.
:::

## What a stability scan does not find

- **Load problems.** A scan reads code. It does not tell you how many
  requests per second Snipbox handles, or what happens when SQLite is
  busy. That needs a load test (Chapter 24).
- **Problems in code paths no test runs.** The race detector found the
  view counter only because a test sent concurrent requests.
- **Behaviour that depends on the environment**: a full disk, a database
  file without write permission, a slow network. Ask about them by name
  ("what happens when the database file is read-only?") and check the
  answer by trying it.

A clean scan is not a stable app. It is one less list of known problems.

## Summary

- Run the deterministic tools first: `go vet`, `staticcheck`,
  `govulncheck`, `go test -race`.
- Then ask Claude for a scan in plan mode, with a checklist, a
  reproduction for each finding, and "unconfirmed" for doubts.
- Write the findings to a file with a status column.
- Reproduce every finding before you fix it. Expect some to be wrong or
  smaller than claimed.

## Homework

The files are in `exercises/25/homework/`.

::: homework
### Problem 1 — Scan v2

Run `go vet`, `staticcheck` and `go test -race` on
`projects/04-snipbox-v2/finished/`. Write down what each one reports.
Then name two stability problems of v2 that none of the tools can find.

### Problem 2 — Real or not

`exercises/25/homework/claims.txt` lists six findings from a scan of the
starter. For each one, decide whether it is real, half right or wrong.
Give the line of code or the command that decides it.

### Problem 3 — Reproduce the leak in a test

The webhook finding was confirmed with a script and `ss`. Write a Go
test that shows it: start an `httptest.Server` whose handler blocks until
the test ends, point `SNIPBOX_WEBHOOK_URL` at it (`t.Setenv`), call
`a.notify` in a goroutine, and check that it has not returned after one
second. The test should pass on the starter and fail once the webhook
client has a timeout shorter than that.

### Challenge — Try to crash it

The race detector reports the view counter race. Try to make the server
crash with `fatal error: concurrent map writes`: build the starter
without `-race`, save a public snippet, and send many concurrent requests
to its page. `exercises/25/hammer/` is a small load generator
(`go run . URL WORKERS SECONDS`). Write down how many requests you sent
and whether the server stopped. Then explain why the race must be fixed
whatever your result was.
:::

Stuck or finished? Open the
[homework solutions page](25-stability-scan-solutions.html).
