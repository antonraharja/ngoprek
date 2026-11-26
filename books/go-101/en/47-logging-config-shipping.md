# 47. Logging, configuration and shipping

The servers and clients so far have run on your own computer, started with `go run`,
watched by you. A program that you hand to someone else, or leave running for days,
needs a few more things. It should write a clear record of what it did. It should take
its settings without anyone changing the code. It should protect itself from slow
clients, and stop without cutting off a visitor halfway through a request. And it should
be one file that you can copy anywhere, with its version number inside.

This chapter adds those things one at a time, then puts them all into the notes server
from Part 9. Chapter 32 promised the last part: building properly, with version numbers,
smaller files, and builds for Linux.

## Logging with log/slog

So far, servers have reported what happened with `fmt.Println`. That works while you
are watching. Once nobody is watching, the messages are a **log**: a record that someone
reads later, often while looking for one problem among thousands of lines. A useful log
line says *when* something happened, *how serious* it was, and the details as clear
pairs. The standard package **`log/slog`** writes lines like that. This is
`exercises/47/01-slog-basics.go`, inside `main`:

```go
slog.Info("server starting", "addr", "localhost:8080")
slog.Warn("notes file is large", "file", "notes.json", "notes", 950)
slog.Error("could not save", "err", errors.New("disk full"))
slog.Debug("this line is hidden", "reason", "the level is too low")
```

Output:

    2026/11/26 10:15:04 INFO server starting addr=localhost:8080
    2026/11/26 10:15:04 WARN notes file is large file=notes.json notes=950
    2026/11/26 10:15:04 ERROR could not save err="disk full"

The date and time will be yours. Each call has three parts:

- **The level**, from the function's name. There are four: `Debug` for details that
  help only while hunting a bug, `Info` for normal events, `Warn` for something odd that
  the program survived, and `Error` for something that failed.
- **The message**, a short, fixed text. It says *what* happened, and stays the same
  every time, so that you can search for it.
- **Key-value pairs**, which say *which* and *how much*. `"addr", "localhost:8080"`
  becomes `addr=localhost:8080`. The keys are strings, and the values can be anything:
  a number, a string, an error. A value with a space in it gets quotes, as in
  `err="disk full"`.

The `Debug` line is missing. A logger has a **level**, and it drops every line below
it. The level starts at `Info`, so debug lines stay hidden until you ask for them.

Logs go to **standard error**, not standard output. Chapter 32 explained why the two
are kept apart: the results of a program go to stdout, and messages about it go to
stderr. To keep the log of a run in a file, send stderr there with `2>`:

    go run exercises/47/01-slog-basics.go 2> log.txt

Nothing appears on the screen, and `log.txt` holds the three lines.

## Text, JSON, and a level of your own

`slog.Info` and the others use a ready-made default logger. To choose the format and the
level yourself, make a logger with `slog.New` and a **handler**. The handler decides how
each line is written, and where to. This is `exercises/47/02-handlers.go`, inside `main`:

```go
// key=value text, one line per entry.
text := slog.New(slog.NewTextHandler(os.Stderr, nil))
text.Info("note added", "id", 3, "length", 12)

// The same entry as JSON, for programs that read logs.
asJSON := slog.New(slog.NewJSONHandler(os.Stderr, nil))
asJSON.Info("note added", "id", 3, "length", 12)

// Debug entries appear only when the level is set to Debug.
options := &slog.HandlerOptions{Level: slog.LevelDebug}
debug := slog.New(slog.NewTextHandler(os.Stderr, options))
debug.Debug("config loaded", "file", "notes.json")

// With returns a logger that adds the same pairs to every entry.
request := text.With("method", "POST", "path", "/notes")
request.Info("request started")
request.Warn("the note is empty")
```

Output:

    time=2026-11-26T10:15:04.512+07:00 level=INFO msg="note added" id=3 length=12
    {"time":"2026-11-26T10:15:04.5127316+07:00","level":"INFO","msg":"note added","id":3,"length":12}
    time=2026-11-26T10:15:04.512+07:00 level=DEBUG msg="config loaded" file=notes.json
    time=2026-11-26T10:15:04.512+07:00 level=INFO msg="request started" method=POST path=/notes
    time=2026-11-26T10:15:04.512+07:00 level=WARN msg="the note is empty" method=POST path=/notes

The time and the time zone at the end of it will be yours.

- **`slog.NewTextHandler(os.Stderr, nil)`** writes `key=value` text to standard error.
  Even the time, the level and the message are pairs now, which makes every part easy
  to search for.
- **`slog.NewJSONHandler`** writes each entry as one JSON object. People read text more
  easily, but many hosting services collect logs and search them by field, and they
  read JSON. The same calls give either format: only the handler changes.
- **`slog.HandlerOptions`** holds the handler's settings. `nil` means the defaults.
  `Level: slog.LevelDebug` lets debug lines through. The four levels are
  `slog.LevelDebug`, `slog.LevelInfo`, `slog.LevelWarn` and `slog.LevelError`.
- **`With`** returns a new logger that adds the same pairs to every line. A handler can
  make one at the start of a request, and every line it logs after that says which
  request it belongs to.

`slog.SetDefault(logger)` makes your logger the default one, so that `slog.Info` and the
others use it from then on. The notes server at the end of this chapter does that.

::: try-this
Change the level in `exercises/47/02-handlers.go` to `slog.LevelWarn`. Which lines
disappear? Then add `options` to the JSON handler as well.
:::

## Settings from flags and environment variables

The notes server needs settings: the address to listen on, the file to keep the notes
in, and the log level and format. Chapter 32 gave programs flags. There is a second
common way to pass settings: **environment variables**. Every program starts with a
list of named text values from the terminal that started it. `PATH`, which tells
Windows where to look for programs, is one of them.

In PowerShell, you set one for the current window with `$env:`:

    $env:NOTES_ADDR = "localhost:9090"

Every program started from this window now sees `NOTES_ADDR`. Close the window, and it
is gone. To remove it sooner:

    Remove-Item Env:NOTES_ADDR

Hosting services and tools that start servers often pass settings this way, because it
needs no change to the command that starts the program. Flags are handier when you type
the command yourself. A good program accepts both, with a clear order: **a flag beats an
environment variable, which beats the default.** This is
`exercises/47/03-config.go`:

```go
// config holds every setting the program reads at the start.
type config struct {
	addr      string
	dataFile  string
	logLevel  string
	logFormat string
}

// envOr returns the environment variable called name, or fallback when it is
// not set.
func envOr(name, fallback string) string {
	value, ok := os.LookupEnv(name)
	if !ok {
		return fallback
	}
	return value
}
```

`os.LookupEnv` returns the value and a bool that says whether the variable is set, like
`hp, ok := stats["hp"]` for a map in Chapter 23. There is also `os.Getenv`, which returns
only the value, and `""` when the variable is not set. That cannot tell "not set" apart
from "set to nothing", so `LookupEnv` is the better choice here.

`loadConfig` gives each flag the environment variable, or else the default, as its
default value:

```go
func loadConfig() (config, error) {
	var cfg config
	flag.StringVar(&cfg.addr, "addr", envOr("NOTES_ADDR", "localhost:8080"),
		"address to listen on (env NOTES_ADDR)")
	flag.StringVar(&cfg.dataFile, "file", envOr("NOTES_FILE", "notes.json"),
		"file to keep the notes in (env NOTES_FILE)")
	flag.StringVar(&cfg.logLevel, "log-level", envOr("NOTES_LOG_LEVEL", "info"),
		"debug, info, warn or error (env NOTES_LOG_LEVEL)")
	flag.StringVar(&cfg.logFormat, "log-format", envOr("NOTES_LOG_FORMAT", "text"),
		"text or json (env NOTES_LOG_FORMAT)")
	flag.Parse()

	_, err := parseLevel(cfg.logLevel)
	if err != nil {
		return config{}, err
	}
	if cfg.logFormat != "text" && cfg.logFormat != "json" {
		return config{}, fmt.Errorf("log format must be text or json, not %q", cfg.logFormat)
	}
	if cfg.addr == "" {
		return config{}, fmt.Errorf("the address is empty")
	}
	return cfg, nil
}
```

That one trick gives the right order. With no flag, the flag keeps its default, which
already holds the environment variable if there is one. With a flag, the typed value
replaces it.

`flag.StringVar` is a form of `flag.String` that you have not seen. Instead of returning
a pointer, it takes the address of a variable to fill, here a field of `cfg`. All the
settings then end up in one struct, which is easy to pass around.

`parseLevel` turns `"debug"`, `"info"`, `"warn"` or `"error"` into a `slog.Level`, with a
`switch`, and returns an error for anything else. Every setting is checked here, at the
start, before the program does anything. A typing mistake stops the program at once
with a clear message, not an hour later in the middle of the night.

Three runs, in one PowerShell window:

    go run exercises/47/03-config.go
    addr:       localhost:8080
    file:       notes.json
    log level:  info
    log format: text

    $env:NOTES_ADDR = "localhost:9090"
    go run exercises/47/03-config.go
    addr:       localhost:9090
    file:       notes.json
    log level:  info
    log format: text

    go run exercises/47/03-config.go -addr localhost:7070 -log-level loud
    Error: log level must be debug, info, warn or error, not "loud"
    exit status 1

`-h` lists the flags, and each default shows the environment variable when it is set.
The help text names the variables, so users can find them:

      -addr string
        	address to listen on (env NOTES_ADDR) (default "localhost:9090")

Run `Remove-Item Env:NOTES_ADDR` when you are done, or the next examples will listen on
port 9090.

::: warn
Never put a password or a secret key in the code, or in a default value. Anyone with the
`.exe` can find it. Settings like that come from an environment variable or a file that
only the right people can read.
:::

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
`http.NewServeMux` as in Chapter 45. The limits are `time.Duration` values from Chapter 35:

| Field | How long the client gets |
|-------|--------------------------|
| `ReadHeaderTimeout` | To send the first line and the headers of a request. |
| `ReadTimeout` | To send the whole request, body included. |
| `WriteTimeout` | For the server to read the request, run the handler and send the reply. |
| `IdleTimeout` | To send the next request on a connection it keeps open. |

The numbers above suit a small app with forms and a JSON API. A handler that needs more
than ten seconds would be cut off by `WriteTimeout`, so a server that uploads large files
needs larger numbers. `srv.ListenAndServe()` starts it, and like the function of the same
name, it only returns when something has gone wrong.

Run it and open `http://localhost:8080`:

    2026/11/26 10:15:04 INFO server starting addr=localhost:8080

If the port is taken, the error is logged and the program exits with code 1:

    2026/11/26 10:15:04 ERROR server stopped err="listen tcp 127.0.0.1:8080: bind: address already in use"
    exit status 1

On Windows, the end of the message after `bind:` is worded differently, as in
Chapter 40.

## Stopping cleanly

Press Ctrl+C, and the server above dies at once. A visitor whose request was running
gets no reply, and a save that was halfway done is cut off. A clean stop, often called a
**graceful shutdown**, has three steps: stop taking new requests, let the running ones
finish, then exit. `http.Server` has a method for it, `Shutdown`, and Chapter 39 showed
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

    curl.exe http://localhost:8080/slow

While `curl.exe` waits, press Ctrl+C in the server's terminal. The server logs:

    time=2026-11-26T10:15:04.512+07:00 level=INFO msg="server starting" addr=localhost:8080
    time=2026-11-26T10:15:09.031+07:00 level=INFO msg="shutting down" wait="up to 10s"
    time=2026-11-26T10:15:12.640+07:00 level=INFO msg="server stopped"

and `curl.exe` still gets its reply:

    Done, after 5 seconds.

`server stopped` comes a few seconds after `shutting down`: that is the server waiting
for the slow request. Try the same with `exercises/47/04-server-timeouts.go`, which has
no `/slow`, but would cut any running request off: `curl.exe` gets no reply, and prints
an error instead.

## Files inside the program: embed

Chapter 43 read templates from a folder with `template.ParseFiles`, and the Part 9
projects said "run this program from its own folder". The path `templates/home.html` is
relative, so a program started anywhere else cannot find its templates. A program that
you hand to someone must not depend on that.

The package **`embed`** puts files *inside* the program when it is built. This is
`exercises/47/06-embed/main.go`, a module with a `templates` folder and a `static` folder
next to it:

```go
// files holds the folders templates and static, read when the program is
// built. The comment must sit right above the variable, with no space after //.
//
//go:embed templates static
var files embed.FS
```

The line `//go:embed templates static` looks like a comment, but it is a **directive**:
an instruction to `go build`. It says "put the folders `templates` and `static` into the
variable below". The variable has the type `embed.FS`, a small read-only file system that
lives in memory. The rules are strict:

- The directive sits right above a package-level variable, and is written `//go:embed`,
  with no space after `//`. With a space, it is only a comment, and the variable stays
  empty.
- The file must `import "embed"`.
- The names are relative to the folder of the `.go` file, and cannot go up with `..`.
  Several names are separated by spaces. A name can also be a single file, or a pattern
  like `templates/*.html`.

Two functions from earlier chapters have a form that reads from such a file system:

```go
parsed, err := template.ParseFS(files, "templates/*.html")
```

```go
// The paths inside files start with static/, the same as the URLs.
mux.Handle("GET /static/", http.FileServerFS(files))
```

- **`template.ParseFS`** is `template.ParseFiles` for an `embed.FS`, and it takes
  patterns like `templates/*.html`.
- **`http.FileServerFS`** makes a handler that serves files from it. A request for
  `/static/style.css` gets the file `static/style.css` inside `files`.

Run it from its folder:

    cd exercises/47/06-embed
    go run .

The page at `http://localhost:8080` is green: its stylesheet came from inside the
program. Now build it into `go-work`, which is three folders up, and run it from there:

    go build -o ..\..\..\embeddemo.exe .
    cd ..\..\..
    .\embeddemo.exe

The page is the same, although there is no `templates` folder in `go-work`. The files
were read once, when the program was built. That is also the one thing to remember:
after you change a template, build again. `go run .` builds every time, so it always
shows the latest files.

::: try-this
Change the text in `exercises/47/06-embed/templates/home.html`. Run the old
`embeddemo.exe` again, and the page has not changed. Build it again, and it has.
:::

## Checking with go vet

Some mistakes compile and run, but are still wrong. This is
`exercises/47/07-vet-finds.go`, inside `main`:

```go
count := 3
fmt.Printf("Saved %d notes to %s\n", count)
slog.Info("saved", "count", count, "file")
```

Output:

    Saved 3 notes to %!s(MISSING)
    2026/11/26 10:15:04 INFO saved count=3 !BADKEY=file

`%s` has no value to fill it, and `"file"` is a key with no value, so `slog` marks it
`!BADKEY`. Neither stops the program. In a log that nobody reads until something breaks,
mistakes like these stay hidden for months.

**`go vet`** looks for this kind of mistake without running the program:

    go vet exercises/47/07-vet-finds.go

After a line or two starting with `#`, which name the package, it reports both:

    exercises\47\07-vet-finds.go:15:2: fmt.Printf format %s reads arg #2, but call has 1 arg
    exercises\47\07-vet-finds.go:16:2: call to slog.Info missing a final value

In a module, run `go vet ./...` from the top folder, as in Chapter 25. It checks every
package, and prints nothing when it finds nothing. Make it a habit before every build
that you hand to someone.

## Building to ship

Chapter 32 built a `.exe` with `go build -o`. Three more things make it ready to hand
over.

### A version number

When someone reports a problem, the first question is "which version do you have?". The
program should be able to answer. Give `package main` a variable:

```go
// version is replaced when building with -ldflags "-X main.version=...".
var version = "dev"
```

and set it when building:

    go build -ldflags "-X main.version=1.0.0" -o notes.exe .

`-ldflags` passes settings to the **linker**, the last step of `go build`, which joins
everything into one file. `-X main.version=1.0.0` tells it to put `"1.0.0"` in the
variable `version` of package `main`. A plain `go run` or `go build` leaves it as
`"dev"`, so a copy built by hand is never mistaken for a real release.

`-X` only works on a package-level `string` variable, not on a constant. If the name is
wrong, for example `main.Version` with a capital letter, nothing is replaced and nothing
is reported: the program just says `dev`. Check the result.

### A smaller file

The linker also puts in a table of names and extra information for debuggers. A program
you ship does not need them. `-s` leaves the table out, and `-w` the debugger
information. Several linker settings go into one `-ldflags`, separated by spaces:

    go build -ldflags "-s -w -X main.version=1.0.0" -o notes.exe .

The `.exe` is noticeably smaller, often by a quarter or more. If the program crashes,
the message still names the functions, so you lose nothing you would use.

### Building for Linux

Many servers run Linux, not Windows. Go can build a program for another system from
your own computer. This is called **cross-compiling**. Two settings choose the target:
**`GOOS`**, the operating system, and **`GOARCH`**, the kind of processor. `go env`
shows what they are now:

    go env GOOS GOARCH
    windows
    amd64

They are environment variables, so you set them with `$env:`, build, and remove them
again:

    $env:GOOS = "linux"
    $env:GOARCH = "amd64"
    go build -ldflags "-s -w -X main.version=1.0.0" -o notes-linux .
    Remove-Item Env:GOOS, Env:GOARCH

`notes-linux` is a Linux program. It has no `.exe` at the end, because Linux does not use
one, and it cannot run on Windows. Copy it to a Linux computer, and it runs there with no
Go installed. Common targets:

| `GOOS` | `GOARCH` | For |
|--------|----------|-----|
| `windows` | `amd64` | Most Windows PCs. |
| `linux` | `amd64` | Most Linux servers. |
| `linux` | `arm64` | A Raspberry Pi with a 64-bit system, and some servers. |
| `darwin` | `arm64` | A Mac with an Apple chip. |

::: warn
Do not forget `Remove-Item`. While `GOOS` is `linux`, every `go build` in that window
makes Linux programs, and `go run` fails because Windows cannot start them.
:::

Cross-compiling just works because the programs in this book are pure Go, using only the
standard library. Embedded files come along too.

## Putting it together: the notes server

`exercises/47/08-notes-server/` is the notes server from Chapter 44 with a JSON list from
Chapter 45, and everything from this chapter. It is one long `main.go`, in sections:

- **Settings**: `loadConfig` as above, plus a `-version` flag, and `newLogger`, which
  makes a text or JSON logger at the chosen level.
- **Notes and the file they live in**: the `noteStore` with its mutex.
- **Web**: the handlers, and `logRequests`, which logs every request at the debug level.
- **Starting and stopping**: `run`, with the time limits and the clean stop.

The template and the stylesheet are embedded. `main` is short:

```go
func main() {
	cfg, err := loadConfig()
	if err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		os.Exit(1)
	}
	if cfg.showVersion {
		fmt.Println("notes", version)
		return
	}

	logger, err := newLogger(cfg)
	if err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		os.Exit(1)
	}
	slog.SetDefault(logger)

	err = run(cfg)
	if err != nil {
		slog.Error("server failed", "err", err)
		os.Exit(1)
	}
}
```

Errors in the settings are printed with `fmt`, because the logger does not exist yet.
From then on, everything goes through `slog`. Check it, build it and run it:

    cd exercises/47/08-notes-server
    go vet ./...
    go build -ldflags "-s -w -X main.version=1.0.0" -o notes.exe .
    .\notes.exe -version
    notes 1.0.0

    .\notes.exe -log-level debug
    time=2026-11-26T10:20:31.118+07:00 level=INFO msg="server starting" addr=localhost:8080 file=notes.json notes=0 version=1.0.0

Open `http://localhost:8080` and add a note. With the debug level, every request gets a
line, including the stylesheet and the browser's request for an icon:

    time=2026-11-26T10:20:44.902+07:00 level=INFO msg="note added" id=1
    time=2026-11-26T10:20:44.903+07:00 level=DEBUG msg=request method=POST path=/notes took=1.2073ms
    time=2026-11-26T10:20:44.910+07:00 level=DEBUG msg=request method=GET path=/ took=503.1µs

Press Ctrl+C, and it logs `shutting down` and `server stopped`. `notes.exe` is the only
file it needs: copy it to any folder and start it there, and `notes.json` appears in that
folder. Go back up to `go-work` with `cd ../../..` when you are done.

All of `main.go` lives in one package, `main`, and it is getting long. The next chapter
splits a program like this into packages, each with one job.

::: try-this
Start `notes.exe` with `-log-format json`. Then set `$env:NOTES_LOG_LEVEL = "warn"` and
start it again: the start line is gone, because it is at the info level. Remove the
variable afterwards.
:::

## Homework

Homework starters are in `exercises/47/homework/`. Each one runs as it is. Problems 1 to
3 are single files, run from `go-work`. The challenge is a folder with its own `go.mod`,
so `cd` into it and use `go run .`.

::: homework
### Problem 1 — Log it

Open `exercises/47/homework/01-log-it.go`. It checks temperature readings and reports
with `fmt.Println`. Change it to `log/slog`: a normal reading at the info level, a
reading above 30 at the warn level, and one below -40, a broken sensor, at the error
level, each with `sensor` and `celsius`. Log `checking` at the debug level before each
check. A `-json` flag picks the JSON handler, and a `-debug` flag shows the debug lines.
The summary line stays on standard output.

### Problem 2 — Settings from the environment

Open `exercises/47/homework/02-greeter-config.go`. Give it two settings, each with a
flag, an environment variable and a default: `-name` (`GREET_NAME`, default `friend`) and
`-times` (`GREET_TIMES`, default 1, from 1 to 10). A `GREET_TIMES` that is not a whole
number, or a `-times` outside 1 to 10, is an error: print it to standard error and exit
with code 1.

### Problem 3 — Stop cleanly

Open `exercises/47/homework/03-clean-stop.go`. Give the server its own `ServeMux` and an
`http.Server` with the four time limits, log with `slog` instead of `fmt.Println`, and
make Ctrl+C let a running `/wait` request finish. Do the work in `run(logger) error`, and
exit with code 1 from `main` if `run` returns an error.

### Challenge — Ship it

Open the folder `exercises/47/homework/04-ship-it`. The server reads its template from the
disk, and its address is fixed. Embed the template, take the address from `-addr`, or
`HELLO_ADDR`, or `localhost:8080`, show a version on the page, and make `-version` print
`hello <version>`. Then build `hello.exe` with version `1.0.0` into `go-work` and run it
from there, and build a Linux version too.
:::

Stuck or done? Open the [homework solutions page](47-logging-config-shipping-solutions.html).
