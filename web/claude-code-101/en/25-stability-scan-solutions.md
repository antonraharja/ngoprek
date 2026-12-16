# 25. A stability scan — Homework solutions

The files are in `exercises/25/homework/solutions/`.

## Problem 1 — Scan v2

**How to think about it.** Run each tool and write down its result, even
when the result is "nothing". Then think about the request path of the
app: what happens between the connection being opened and the response
being written, and which of those steps has no limit.

**Worked solution.** In `projects/04-snipbox-v2/finished/`:

```bash
go vet ./...
staticcheck ./...
go test -race ./...
```

`go vet` and `staticcheck` print nothing and exit with 0. The tests pass:

    ok  	example.com/snipbox	3.198s

Two stability problems that none of these tools can find:

- **No server timeouts.** `main.go` builds `&http.Server{Addr: ...,
  Handler: ...}` with no `ReadHeaderTimeout`, `ReadTimeout`,
  `WriteTimeout` or `IdleTimeout`. `exercises/25/slowheader.py` keeps a
  connection open for as long as it likes. No test opens a slow
  connection, and no linter knows how long your requests should take.
- **No graceful shutdown.** `log.Fatal(srv.ListenAndServe())` means
  SIGTERM ends the process at once, in the middle of any request. A test
  suite never sends a signal to the server.

Others are fine too, for example the body size of forms (limited only by
the 10 MB default of `ParseForm`).

**Common mistake.** Treating "all tools pass" as "no problems". The
weekend starter passes the same tools.

## Problem 2 — Real or not

**How to think about it.** For each claim, find the line the claim is
about, and check whether the mechanism it describes is in the code.
Then check whether the consequence follows.

**Worked solution.**

1. **Wrong.** `ListSnippets` passes the search through a placeholder
   (`s.title LIKE ? ESCAPE '\'`) and the pattern is built by
   `escapeLike`. Nothing from the search reaches the SQL text. (The
   `sort` parameter does, which is finding 2 in Chapter 26; a scan can
   point at the right function for the wrong reason.)
2. **Wrong.** `ListSnippets` has `defer rows.Close()` directly after the
   query, so the rows are closed on every return, including the error
   return in the loop.
3. **Real.** `main.go` has `srv := &http.Server{Addr: cfg.addr, Handler:
   app.routes()}`. `python3 exercises/25/slowheader.py 4000 30` prints
   `still open after 30s`.
4. **Wrong.** `scanSnippet` calls `time.Parse` and returns its error
   (`bad created time`). `time.Parse` does not panic on bad input.
5. **Wrong, and the truth is worse.** `net/http` recovers a panic in the
   handler's goroutine and closes the connection. `go a.notify(sn)` runs
   in a new goroutine, which nobody recovers: a panic there stops the
   whole server. Nothing in `notify` panics today, but the claim gets the
   consequence backwards.
6. **Real.** `log.Fatal(srv.ListenAndServe())` and no signal handling.
   Go's default action for SIGTERM ends the process immediately.

Three of six claims are wrong. That ratio is not unusual for a scan that
was asked to find problems: it will find some, even where there are none.

## Problem 3 — Reproduce the leak in a test

**How to think about it.** The test needs a webhook that never answers
while the test runs, and a way to say "this call has not returned yet".
A channel closed when `notify` returns, and a `select` with a one-second
`time.After`, do that.

**Worked solution.** `exercises/25/homework/solutions/notify_test.go`:

```go
func TestNotifyHangs(t *testing.T) {
	release := make(chan struct{})
	hook := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		<-release // never answer while the test runs
	}))
	defer hook.Close()
	defer close(release) // runs first: lets the handler return so Close does not block

	t.Setenv("SNIPBOX_WEBHOOK_URL", hook.URL)
	a, _ := newTestServer(t)

	done := make(chan struct{})
	go func() {
		a.notify(Snippet{ID: 1, Owner: "ana", Title: "hello"})
		close(done)
	}()
	select {
	case <-done:
		t.Fatal("notify returned; the webhook never answered, so it should still wait")
	case <-time.After(time.Second):
	}
}
```

On the starter:

    --- PASS: TestNotifyHangs (1.00s)

The order of the two `defer` lines matters. Deferred calls run last in,
first out, so `close(release)` runs before `hook.Close()`.
`httptest.Server.Close` waits for running handlers, and the handler only
returns once `release` is closed.

This test documents the bug; it does not guard against it. After the fix
in Chapter 28 (a client with a 5 second timeout) it still passes, because
5 seconds is longer than 1. The test you keep is the opposite: give the
client a short timeout in the test, and assert that `notify` **does**
return within it.

## Challenge — Try to crash it

**Worked solution.** Build the starter, save one public snippet, and run
the load generator against its page with 100 workers for 10 seconds:

```bash
cd exercises/25/hammer
go run . http://localhost:4000/snippets/1 100 10
```

    ok 136178, failed 0

The server was still running afterwards, and its log showed nothing but
the `listening` line. In this run, 136,178 requests did not trigger the
`concurrent map writes` check. Your result can differ: it depends on the
number of CPU cores, the Go version and timing.

Why fix it anyway:

- The Go runtime detects concurrent map writes on a best-effort basis.
  Not crashing in a test does not mean it cannot crash in production,
  under a different load on a different machine.
- Even without a crash, the counter loses increments, and a map that is
  written while it grows can end up in a broken state.
- The race detector's report is a fact about the code: two goroutines
  access the same memory, one of them writes, nothing orders them. That
  is a bug whatever any single run shows.

This is a case where a reproduction by load is the wrong test. The race
detector is the reproduction.
