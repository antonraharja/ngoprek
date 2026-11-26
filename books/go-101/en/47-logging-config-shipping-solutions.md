# 47. Logging, configuration and shipping — Homework solutions

The solution files are in `exercises/47/homework/solutions/`. Run problems 1 to 3 from
`go-work`, as usual. The challenge is a folder with its own `go.mod`. In the outputs, the
times will be yours.

## Problem 1 — Log it

**Problem.** Replace `fmt.Println` with log lines at the right level, and let two flags
choose the format and whether debug lines show.

**How to think about it.** Three separate decisions. The *format* picks the handler:
`NewJSONHandler` or `NewTextHandler`. The *level* goes into `HandlerOptions`. The level
of *each line* comes from which method you call: `Info`, `Warn`, `Error` or `Debug`. The
first two depend only on the flags, so a small function can build the logger once. The
details that were glued into the text, the sensor and the temperature, become pairs. The
message becomes a fixed text, so `too hot` is the same for every sensor.

**Worked solution.**

```go
func newLogger(asJSON, debug bool) *slog.Logger {
	options := &slog.HandlerOptions{Level: slog.LevelInfo}
	if debug {
		options.Level = slog.LevelDebug
	}
	if asJSON {
		return slog.New(slog.NewJSONHandler(os.Stderr, options))
	}
	return slog.New(slog.NewTextHandler(os.Stderr, options))
}
```

and in `main`:

```go
asJSON := flag.Bool("json", false, "write the log as JSON")
debug := flag.Bool("debug", false, "show debug lines too")
flag.Parse()

logger := newLogger(*asJSON, *debug)

problems := 0
for _, r := range readings {
	logger.Debug("checking", "sensor", r.sensor)

	if r.celsius < -40 {
		logger.Error("broken sensor", "sensor", r.sensor, "celsius", r.celsius)
		problems++
	} else if r.celsius > 30 {
		logger.Warn("too hot", "sensor", r.sensor, "celsius", r.celsius)
		problems++
	} else {
		logger.Info("ok", "sensor", r.sensor, "celsius", r.celsius)
	}
}

fmt.Printf("%d readings, %d problems\n", len(readings), problems)
```

With no flags:

    time=2026-11-26T10:15:04.512+07:00 level=INFO msg=ok sensor=kitchen celsius=24
    time=2026-11-26T10:15:04.512+07:00 level=WARN msg="too hot" sensor=attic celsius=35
    time=2026-11-26T10:15:04.512+07:00 level=ERROR msg="broken sensor" sensor=garden celsius=-99
    time=2026-11-26T10:15:04.512+07:00 level=INFO msg=ok sensor=garage celsius=18
    4 readings, 2 problems

`ok` has no quotes, because it has no space. With `-json -debug`, the first lines are:

    {"time":"2026-11-26T10:15:04.5127316+07:00","level":"DEBUG","msg":"checking","sensor":"kitchen"}
    {"time":"2026-11-26T10:15:04.5127316+07:00","level":"INFO","msg":"ok","sensor":"kitchen","celsius":24}

Add `2> log.txt` to the command, and only the summary stays on the screen.

**Common mistakes.**

- Writing `logger.Warn("too hot: " + r.sensor)`. It works, but the sensor is now part of
  the message, so you can no longer search for every `too hot`, or for every line about
  the attic.
- Making the logger with `os.Stdout`. The log and the summary then mix on standard
  output, and `2> log.txt` catches nothing.
- Passing `nil` as the options when `-debug` is set, or making the options but not
  passing them to the handler. The level stays at info, and the `checking` lines never
  show.

## Problem 2 — Settings from the environment

**Problem.** Two settings, each from a flag, an environment variable or a default, in
that order, with checks.

**How to think about it.** The order comes from the trick in the chapter: the
environment variable, or else the default, becomes the flag's default. `-name` is a
string, so `envOr` from the chapter is enough. `-times` is a number, but environment
variables are always text, so `GREET_TIMES` must go through `strconv.Atoi`, and that can
fail. A small `envInt` does that, and returns an error. It runs before the flags are made,
because the flag needs its result as a default. The check for 1 to 10 runs last, after
`flag.Parse`, so that it applies to the value that won, whichever it came from.

**Worked solution.**

```go
// envInt is envOr for a whole number. A value that is not one is an error.
func envInt(name string, fallback int) (int, error) {
	value, ok := os.LookupEnv(name)
	if !ok {
		return fallback, nil
	}
	n, err := strconv.Atoi(value)
	if err != nil {
		return 0, fmt.Errorf("%s must be a whole number, not %q", name, value)
	}
	return n, nil
}

func loadConfig() (config, error) {
	times, err := envInt("GREET_TIMES", 1)
	if err != nil {
		return config{}, err
	}

	var cfg config
	flag.StringVar(&cfg.name, "name", envOr("GREET_NAME", "friend"),
		"who to greet (env GREET_NAME)")
	flag.IntVar(&cfg.times, "times", times,
		"how many times, from 1 to 10 (env GREET_TIMES)")
	flag.Parse()

	if cfg.times < 1 || cfg.times > 10 {
		return config{}, fmt.Errorf("times must be from 1 to 10, not %d", cfg.times)
	}
	return cfg, nil
}
```

`main` calls `loadConfig`, prints an error to standard error with `os.Exit(1)`, and then
greets. Some runs in one PowerShell window:

    go run exercises/47/homework/solutions/02-greeter-config.go
    Hello, friend!

    $env:GREET_NAME = "Arif"
    $env:GREET_TIMES = "2"
    go run exercises/47/homework/solutions/02-greeter-config.go
    Hello, Arif!
    Hello, Arif!

    go run exercises/47/homework/solutions/02-greeter-config.go -name Keiko -times 3
    Hello, Keiko!
    Hello, Keiko!
    Hello, Keiko!

    $env:GREET_TIMES = "two"
    go run exercises/47/homework/solutions/02-greeter-config.go
    Error: GREET_TIMES must be a whole number, not "two"
    exit status 1

    go run exercises/47/homework/solutions/02-greeter-config.go -times 11
    Error: GREET_TIMES must be a whole number, not "two"
    exit status 1

The last run shows a choice: a broken `GREET_TIMES` is an error even when `-times` is
given. It is wrong either way, and saying so early is better than hiding it. Remove both
variables with `Remove-Item Env:GREET_NAME, Env:GREET_TIMES`, and `-times 11` gives
`Error: times must be from 1 to 10, not 11`.

**Common mistakes.**

- Checking the range before `flag.Parse`. Only the environment value is checked, and
  `-times 50` gets through.
- Ignoring the error from `strconv.Atoi` and using 0. A typing mistake in the variable
  then turns into "greet nobody", with no message.
- Using `os.Getenv` and treating `""` as "not set". That works in PowerShell, which removes a
  variable set to `""`. On Linux and macOS a variable can be set and empty, and then
  `Getenv` cannot tell it from a missing one. `LookupEnv` tells the two apart, and you
  decide.

## Problem 3 — Stop cleanly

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

Start it, run `curl.exe http://localhost:8080/wait` in a second terminal, and press
Ctrl+C in the first while it waits:

    time=2026-11-26T10:15:04.512+07:00 level=INFO msg="server starting" addr=localhost:8080
    time=2026-11-26T10:15:05.880+07:00 level=INFO msg="shutting down"
    time=2026-11-26T10:15:07.391+07:00 level=INFO msg="server stopped"

`curl.exe` prints `Finished waiting.`, and the program ends with no `exit status` line,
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

## Challenge — Ship it

**Problem.** Embed the template, take the address from settings, add a version, and
build the program for Windows and Linux.

**How to think about it.** Four small changes, each from one section of the chapter.
The embedded template replaces `template.ParseFiles` with `template.ParseFS`. The
address is one flag with `envOr`. The version is a `var` that `-ldflags` can replace,
passed to the template in place of `"TODO"`. `-version` is a bool flag, checked straight
after `flag.Parse`, before anything else happens. The server gets its own router and
time limits too, as it should now.

**Worked solution.** The new parts of `main.go`:

```go
// version is replaced when building with -ldflags "-X main.version=...".
var version = "dev"

//go:embed templates
var files embed.FS
```

`handleHome` passes `version` to the template. `main` begins:

```go
addr := flag.String("addr", envOr("HELLO_ADDR", "localhost:8080"),
	"address to listen on (env HELLO_ADDR)")
showVersion := flag.Bool("version", false, "print the version and stop")
flag.Parse()

if *showVersion {
	fmt.Println("hello", version)
	return
}

parsed, err := template.ParseFS(files, "templates/hello.html")
if err != nil {
	slog.Error("could not parse the template", "err", err)
	os.Exit(1)
}
pages = parsed
```

and ends with an `http.Server` at `*addr`, with the four limits, as in
`exercises/47/04-server-timeouts.go`. Build it into `go-work`:

    cd exercises/47/homework/solutions/04-ship-it
    go vet ./...
    go build -ldflags "-s -w -X main.version=1.0.0" -o ..\..\..\..\..\hello.exe .

That is five folders up from the solution, and four from your own starter. Then:

    cd ..\..\..\..\..
    .\hello.exe -version
    hello 1.0.0

    .\hello.exe
    2026/11/26 10:15:04 INFO server starting addr=localhost:8080 version=1.0.0

The page says `This is version 1.0.0.`, although `go-work` has no `templates` folder.
For Linux, back in the module folder:

    $env:GOOS = "linux"
    $env:GOARCH = "amd64"
    go build -ldflags "-s -w -X main.version=1.0.0" -o hello-linux .
    Remove-Item Env:GOOS, Env:GOARCH

**Common mistakes.**

- Writing `// go:embed templates`, with a space. It is only a comment, so `files` is
  empty, and `ParseFS` fails with `pattern matches no files`.
- Writing `//go:embed ../templates` or a full path. Embedded names must be inside the
  module folder, below the `.go` file, so `go build` refuses them.
- Writing `const version = "dev"`. `-X` cannot change a constant, so the program says
  `dev` with no warning.
- Embedding the template but still calling `template.ParseFiles`. Run from its own
  folder, it works, because the file is on the disk there. From `go-work`, it fails. Always
  try the `.exe` from another folder before you hand it over.

## Done?

Your programs can now log, take settings, stop cleanly, and ship as one file for Windows
or Linux. The next chapter, [Chapter 48 — Structuring a larger program](48-structuring-a-program.html),
splits a program that has grown long into packages, each with one job, ready for the
final project.
