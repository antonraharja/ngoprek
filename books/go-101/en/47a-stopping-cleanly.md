# 47a. A server that stops cleanly

Chapter 47 gave a program a log and settings. This page continues with the server
itself. A server that others can reach must protect itself from slow clients, and stop
without cutting off a visitor halfway through a request. At the end, one wrapper logs
every request, whatever the route.

## Time limits for a server

`http.ListenAndServe` from Chapter 40 waits for each client as long as the client
likes. A client that opens a connection and then sends one byte a minute keeps it open
for hours. A few hundred of those, and the server has no room left for real visitors.
For a server that others can reach, make an `http.Server` of your own, with time limits.
This is `exercises/47/04-server-timeouts.go`, inside `main`:

```go
mux := http.NewServeMux()
mux.HandleFunc("GET /{$}", handleHome)

srv := &http.Server{
	Addr:              "localhost:8080",
	Handler:           mux,
	ReadHeaderTimeout: 5 * time.Second,
	ReadTimeout:       10 * time.Second,
	WriteTimeout:      10 * time.Second,
	IdleTimeout:       60 * time.Second,
}

slog.Info("server starting", "addr", srv.Addr)
err := srv.ListenAndServe()
slog.Error("server stopped", "err", err)
os.Exit(1)
```

`http.Server` is a struct, and `http.ListenAndServe` makes one with no limits behind your
back. Here you fill in the fields yourself. `Handler` is the router, made with
`http.NewServeMux` as in Chapter 45a. The limits are `time.Duration` values from Chapter 35:

| Field | What it limits |
|-------|----------------|
| `ReadHeaderTimeout` | The time the client has to send the first line and the headers of a request. |
| `ReadTimeout` | The time the client has to send the whole request, body included. |
| `WriteTimeout` | The time the server has to read the request, run the handler and send the reply. |
| `IdleTimeout` | How long an open connection may wait for the client's next request. A browser keeps a connection open and sends several requests through it. |

The numbers above suit a small app with forms and a JSON API. A handler that needs more
than ten seconds would be cut off by `WriteTimeout`, so a server that receives large
uploads, or sends large files, needs larger numbers. `srv.ListenAndServe()` starts it, and like the function of the same
name, it only returns when something has gone wrong.

Run it, and open `http://localhost:8080`:

```bash
go run exercises/47/04-server-timeouts.go
```

Output:

    2026/11/26 10:15:04 INFO server starting addr=localhost:8080

If the port is taken, the error is logged and the program exits with code 1. On Windows:

Output:

    2026/11/26 10:15:04 ERROR server stopped err="listen tcp 127.0.0.1:8080: bind: Only one usage of each socket address (protocol/network address/port) is normally permitted."
    exit status 1

On Ubuntu, the end of the message after `bind:` is different, as in Chapter 40:

Output:

    2026/11/26 10:15:04 ERROR server stopped err="listen tcp 127.0.0.1:8080: bind: address already in use"
    exit status 1

## Stopping cleanly

Press Ctrl+C, and the server above dies at once. A visitor whose request was running
gets no reply, and a save that was halfway done is cut off. A clean stop, often called a
**graceful shutdown**, has three steps: stop taking new requests, let the running ones
finish, then exit. `http.Server` has a method for it, `Shutdown`, and Chapter 39a showed
how to notice Ctrl+C with `signal.NotifyContext`. This is
`exercises/47/05-graceful-shutdown.go`. It has a handler that takes five seconds:

```go
// handleSlow pretends to do 5 seconds of work.
func handleSlow(w http.ResponseWriter, r *http.Request) {
	time.Sleep(5 * time.Second)
	fmt.Fprintln(w, "Done, after 5 seconds.")
}
```

The work is in `run`, which returns an error. After making the router and the server, as
above, it does this:

```go
ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt)
defer stop()

// ListenAndServe runs in its own goroutine, so that this one can wait.
serverErr := make(chan error, 1)
go func() {
	serverErr <- srv.ListenAndServe()
}()
logger.Info("server starting", "addr", srv.Addr)

select {
case err := <-serverErr:
	return err
case <-ctx.Done():
}

// A second Ctrl+C now ends the program at once.
stop()
logger.Info("shutting down", "wait", "up to 10s")

shutdownCtx, cancel := context.WithTimeout(context.Background(), 10*time.Second)
defer cancel()

err := srv.Shutdown(shutdownCtx)
if err != nil {
	return fmt.Errorf("shutdown: %w", err)
}

// After Shutdown, ListenAndServe returns http.ErrServerClosed. That is the
// normal way for it to end.
err = <-serverErr
if !errors.Is(err, http.ErrServerClosed) {
	return err
}
logger.Info("server stopped")
return nil
```

Step by step:

- **`ListenAndServe` runs in a goroutine**, as in Chapter 36, because it does not return
  while the server runs. Its result goes into the channel `serverErr`. The channel has
  room for one value, so the goroutine never waits for someone to receive it.
- **The `select`** from Chapter 39 waits for whichever comes first. If the server could
  not start, for example because the port is taken, its error arrives on `serverErr`, and
  `run` returns it. If Ctrl+C is pressed, `ctx` is cancelled, and the code goes on.
- **`stop()`** stops catching Ctrl+C, so that a second press ends the program at once,
  for someone who does not want to wait.
- **`srv.Shutdown(shutdownCtx)`** closes the door: the server stops listening, so no new
  connection gets in. Then it waits until every running request has its reply. The
  context from `context.WithTimeout` limits that wait to ten seconds. If a request is
  still running then, `Shutdown` gives up and returns an error.
- **`<-serverErr`** collects the result of `ListenAndServe`. Once `Shutdown` is called,
  it returns `http.ErrServerClosed`. That error means "stopped as asked", so `run`
  checks for it with `errors.Is` from Chapter 33, and does not report it as a failure.

`main` makes a text logger, calls `run`, and exits with code 1 if it gets an error back.

To see it work, start the server, and in a second terminal ask for the slow page:

Windows:

```bash
curl.exe http://localhost:8080/slow
```

Ubuntu:

```bash
curl http://localhost:8080/slow
```

While curl waits, press Ctrl+C in the server's terminal. The server logs three lines.

Output:

    time=2026-11-26T10:15:04.512+07:00 level=INFO msg="server starting" addr=localhost:8080
    time=2026-11-26T10:15:09.031+07:00 level=INFO msg="shutting down" wait="up to 10s"
    time=2026-11-26T10:15:12.640+07:00 level=INFO msg="server stopped"

curl still gets its reply.

Output:

    Done, after 5 seconds.

`server stopped` comes a few seconds after `shutting down`: that is the server waiting
for the slow request. `exercises/47/04-server-timeouts.go` has no clean stop: press
Ctrl+C there, and it ends at once, with no `shutting down` line, and any request still
running gets no reply.

::: try-this
Start `exercises/47/05-graceful-shutdown.go` again and ask for `/slow`. This time, press
Ctrl+C twice, quickly. The second press ends the program at once, with no `server stopped`
line, and curl gets no reply. That is the `stop()` call at work.
:::

## Wrapping a handler

The notes server in Chapter 47b logs one line for every request, whatever the route. Writing that
line in every handler would mean repeating it, and forgetting it in one. Instead, one
handler wraps all the others. To see how, start with what a handler is.

**`http.Handler`** is an interface from `net/http`, like the ones in Chapter 29. It has one
method:

```go
type Handler interface {
	ServeHTTP(w http.ResponseWriter, r *http.Request)
}
```

Anything with that method is a handler. The router from `http.NewServeMux` is one: it has
`ServeHTTP`, which picks a route and calls its function. That is why Chapter 45b could call
`routes().ServeHTTP` in the tests, and why `http.ListenAndServe` takes the router. A plain
function is not a handler, because a function has no methods. **`http.HandlerFunc(f)`**
turns a function `f` with the right parameters into one: its `ServeHTTP` simply calls `f`.

A wrapper is a function that takes a handler and returns a new one. The new handler does
something, calls the old one, and does something after. This is
`exercises/47/09-wrap-handler.go`:

```go
// logRequests returns a handler that runs next, then logs one line about the
// request: its method, path, status, and how long it took.
func logRequests(next http.Handler) http.Handler {
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		start := time.Now()
		recorder := &statusRecorder{ResponseWriter: w, status: http.StatusOK}

		next.ServeHTTP(recorder, r)

		slog.Info("request", "method", r.Method, "path", r.URL.Path,
			"status", recorder.status, "took", time.Since(start))
	})
}
```

`main` passes `logRequests(mux)` to `http.ListenAndServe`, so every request goes through
the wrapper first. Wrappers like this are often called **middleware**.

The log line should say the status, but the status is written by the handler inside, to
`w`. So the wrapper hands the inner handler a `ResponseWriter` of its own that remembers it:

```go
// statusRecorder is a ResponseWriter that remembers the status code. It
// embeds the real ResponseWriter, so every other method still works.
type statusRecorder struct {
	http.ResponseWriter
	status int
}

// WriteHeader notes the status, then passes it on to the real ResponseWriter.
func (r *statusRecorder) WriteHeader(status int) {
	r.status = status
	r.ResponseWriter.WriteHeader(status)
}
```

This is embedding from Chapter 29, with an interface inside a struct. `statusRecorder`
gets `Header` and `Write` from the real `ResponseWriter`, and its own `WriteHeader` wins
over the embedded one. `status` starts at 200, because a handler that never calls
`WriteHeader` sends 200.

Run it, and in a second terminal ask for `/` and for `/nothing`:

```bash
go run exercises/47/09-wrap-handler.go
```

Windows:

```bash
curl.exe http://localhost:8080/
curl.exe http://localhost:8080/nothing
```

Ubuntu:

```bash
curl http://localhost:8080/
curl http://localhost:8080/nothing
```

The server's terminal shows one line per request. The times will be yours.

Output:

    2026/11/26 10:15:04 INFO server starting addr=localhost:8080
    2026/11/26 10:15:06 INFO request method=GET path=/ status=200 took=7.462µs
    2026/11/26 10:15:08 INFO request method=GET path=/nothing status=404 took=9.538µs

The 404 came from the router, not from your code, and the wrapper still saw it.

## Homework

Homework starters are in `exercises/47/homework/`. Each one runs as it is, from your `Go`
folder. Both are servers on port 8080: stop one with Ctrl+C before you start the other.

::: homework
### Problem 1 — Stop cleanly

Open `exercises/47/homework/03-clean-stop.go`. Give the server its own `ServeMux` and an
`http.Server` with the four time limits, log with `slog` instead of `fmt.Println`, and
make Ctrl+C let a running `/wait` request finish. Do the work in `run(logger) error`, and
exit with code 1 from `main` if `run` returns an error.

### Problem 2 — Closed for maintenance

Open `exercises/47/homework/05-maintenance.go`. It logs every request with
`logRequests`. Write a second wrapper, `maintenance(next http.Handler, on bool)
http.Handler`. While `on` is true, it answers every request itself, with status 503
(`http.StatusServiceUnavailable`) and the text `Closed for maintenance. Back soon.`, and
does not call `next`. While `on` is false, every request goes on to `next`. A
`-maintenance` flag turns it on. Wrap the router so that the log line of a closed request
says `status=503`.
:::

Stuck or done? Open the [homework solutions page](47a-stopping-cleanly-solutions.html).

The chapter continues in [47b. Shipping a program](47b-shipping.html).
