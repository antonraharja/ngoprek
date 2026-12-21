# 47a. A server that stops cleanly — Homework solutions

The solution files are in `exercises/47/homework/solutions/`. Run them from your `Go`
folder, as usual, and stop each server with Ctrl+C before you start the next. In the
outputs, the times will be yours.

## Problem 1 — Stop cleanly

**Problem.** Give the server time limits, a `slog` logger, and a clean stop on Ctrl+C.

**How to think about it.** This is `exercises/47/05-graceful-shutdown.go` with other
routes, so build it from the same pieces in the same order: a router, an `http.Server`
with the four limits, a context for Ctrl+C, `ListenAndServe` in a goroutine, a `select`,
`Shutdown` with a ten-second limit, and a check for `http.ErrServerClosed`. Every
problem becomes a returned error, and `main` is the one place that exits with code 1.

**Worked solution.**

```go
func run(logger *slog.Logger) error {
	mux := http.NewServeMux()
	mux.HandleFunc("GET /{$}", handleHome)
	mux.HandleFunc("GET /wait", handleWait)

	srv := &http.Server{
		Addr:              "localhost:8080",
		Handler:           mux,
		ReadHeaderTimeout: 5 * time.Second,
		ReadTimeout:       10 * time.Second,
		WriteTimeout:      10 * time.Second,
		IdleTimeout:       60 * time.Second,
	}

	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt)
	defer stop()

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

	stop()
	logger.Info("shutting down")

	shutdownCtx, cancel := context.WithTimeout(context.Background(), 10*time.Second)
	defer cancel()

	err := srv.Shutdown(shutdownCtx)
	if err != nil {
		return fmt.Errorf("shutdown: %w", err)
	}
	err = <-serverErr
	if !errors.Is(err, http.ErrServerClosed) {
		return err
	}
	logger.Info("server stopped")
	return nil
}

func main() {
	logger := slog.New(slog.NewTextHandler(os.Stderr, nil))

	err := run(logger)
	if err != nil {
		logger.Error("server failed", "err", err)
		os.Exit(1)
	}
}
```

Start it, run `curl.exe http://localhost:8080/wait` (`curl` on Ubuntu) in a second terminal, and press
Ctrl+C in the first while it waits. The server logs three lines.

Output:

    time=2026-11-26T10:15:04.512+07:00 level=INFO msg="server starting" addr=localhost:8080
    time=2026-11-26T10:15:05.880+07:00 level=INFO msg="shutting down"
    time=2026-11-26T10:15:07.391+07:00 level=INFO msg="server stopped"

curl prints `Finished waiting.`, and the program ends with no `exit status` line,
because it exited with code 0. Start it twice, and the second one logs `server failed`
with the `bind:` error, then `exit status 1`.

**Common mistakes.**

- Calling `srv.ListenAndServe()` without a goroutine. It does not return while the server
  runs, so the `select` is never reached, and Ctrl+C still ends the program at once.
- Making `serverErr` with no buffer, `make(chan error)`. If `run` returns early, nobody
  receives, and the goroutine waits forever. In this program it ends with the program
  anyway, but in a test it would be a goroutine that never finishes.
- Returning the error from `<-serverErr` without the `errors.Is` check. Every clean stop
  then logs `server failed` with `http: Server closed`, and exits with code 1.
- Passing `ctx` to `Shutdown`. It is already cancelled, so `Shutdown` gives up at once,
  and the `/wait` request is cut off. The wait needs a fresh context.

## Problem 2 — Closed for maintenance

**Problem.** Write a wrapper that, when switched on, answers every request with 503
instead of passing it on.

**How to think about it.** A wrapper takes a handler and returns a handler, like
`logRequests`. The new step is that it does not have to call `next`. While the shop is
closed, it answers by itself with `http.Error`, and no handler of the router runs. While
the shop is open, there is nothing to add, so `maintenance` can return `next` itself.

The order of the wrappers decides who sees what. The outer one runs first. For the log to
show the 503 replies, `logRequests` must be on the outside:
`logRequests(maintenance(mux, *closed))`.

**Worked solution.**

```go
// maintenance returns a handler that answers every request with 503 while on
// is true, and passes every request on to next while it is false.
func maintenance(next http.Handler, on bool) http.Handler {
	if !on {
		return next
	}
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		http.Error(w, "Closed for maintenance. Back soon.", http.StatusServiceUnavailable)
	})
}
```

In `main`:

```go
closed := flag.Bool("maintenance", false, "answer every request with 503")
flag.Parse()

mux := http.NewServeMux()
mux.HandleFunc("GET /{$}", handleHome)

// logRequests is on the outside, so it also logs the 503 answers.
slog.Info("server starting", "addr", "localhost:8080", "maintenance", *closed)
err := http.ListenAndServe("localhost:8080", logRequests(maintenance(mux, *closed)))
```

Start it closed:

```bash
go run exercises/47/homework/solutions/05-maintenance.go -maintenance
```

In a second terminal:

Windows:

```bash
curl.exe http://localhost:8080/
```

Ubuntu:

```bash
curl http://localhost:8080/
```

Output:

    Closed for maintenance. Back soon.

The server logs the request with its status.

Output:

    2026/11/26 10:15:04 INFO server starting addr=localhost:8080 maintenance=true
    2026/11/26 10:15:06 INFO request method=GET path=/ status=503 took=7.727µs

Stop it with Ctrl+C and start it without `-maintenance`: curl prints
`Welcome to the shop.`, and the log says `status=200`.

**Common mistakes.**

- Wrapping the other way round, `maintenance(logRequests(mux), *closed)`. While the shop
  is closed, no request gets as far as `logRequests`, so nothing is logged at all.
- Writing the reply with `fmt.Fprintln(w, ...)` first and calling
  `w.WriteHeader(http.StatusServiceUnavailable)` after it. The first write sends the
  status, 200, so the later `WriteHeader` is too late. curl gets the text with status 200,
  the server logs `http: superfluous response.WriteHeader call`, and the request line
  says `status=503`, which is not what was sent. `http.Error` sets the status first, then
  writes the text.
- Calling `next.ServeHTTP(w, r)` after `http.Error`, with no `return` in between. The
  reply then holds both texts.

## Done?

Your servers now have time limits, stop cleanly on Ctrl+C, and log every request from
one wrapper. Chapter 47 continues in [47b. Shipping a program](47b-shipping.html), which
turns a program into one file to hand over.
