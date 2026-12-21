# 47. Logging and settings

The servers and clients so far have run on your own computer, started with `go run`,
watched by you. A program that you hand to someone else, or leave running for days,
needs a few more things. It should write a clear record of what it did, and it should
take its settings without anyone changing the code.

This chapter covers those two: logging with `log/slog`, and settings from flags and
environment variables. Chapter 47a makes a server stop cleanly, and Chapter 47b ships a
program as one file and puts everything into the notes server from Part 9.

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
stderr. To keep the log of a run in a file, send stderr there with `2>`. In PowerShell on
Windows, `2>` adds PowerShell's own error lines around the log and writes the file in another
text encoding, so on Windows the command runs through `cmd /c`, the older Windows terminal,
which writes the lines as they are:

Windows:

```bash
cmd /c "go run exercises/47/01-slog-basics.go 2> log.txt"
```

Ubuntu:

```bash
go run exercises/47/01-slog-basics.go 2> log.txt
```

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
others use it from then on. The notes server in Chapter 47b does that.

::: try-this
Change the level in `exercises/47/02-handlers.go` to `slog.LevelWarn`. Which lines
disappear? Then add `options` to the JSON handler as well.
:::

## Settings from flags and environment variables

The notes server needs settings: the address to listen on, the file to keep the notes
in, and the log level and format. Chapter 32 gave programs flags. There is a second
common way to pass settings: **environment variables**. Every program starts with a
list of named text values from the terminal that started it. `PATH`, which tells
the system where to look for programs, is one of them.

You set one for the current terminal window with `$env:` in PowerShell, or with `export`
in bash on Ubuntu:

Windows:

```bash
$env:NOTES_ADDR = "localhost:9090"
```

Ubuntu:

```bash
export NOTES_ADDR=localhost:9090
```

Every program started from this window now sees `NOTES_ADDR`. Close the window, and it
is gone. To remove it sooner:

Windows:

```bash
Remove-Item Env:NOTES_ADDR
```

Ubuntu:

```bash
unset NOTES_ADDR
```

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

Three runs, in one terminal window:

```bash
go run exercises/47/03-config.go
```

Output:

    addr:       localhost:8080
    file:       notes.json
    log level:  info
    log format: text

Windows:

```bash
$env:NOTES_ADDR = "localhost:9090"
go run exercises/47/03-config.go
```

Ubuntu:

```bash
export NOTES_ADDR=localhost:9090
go run exercises/47/03-config.go
```

Output:

    addr:       localhost:9090
    file:       notes.json
    log level:  info
    log format: text

```bash
go run exercises/47/03-config.go -addr localhost:7070 -log-level loud
```

Output:

    Error: log level must be debug, info, warn or error, not "loud"
    exit status 1

`-h` lists the flags, and each default shows the environment variable when it is set.
The help text names the variables, so users can find them. With `NOTES_ADDR` still set from
above, ask for the help text:

```bash
go run exercises/47/03-config.go -h
```

Part of what it prints:

Output:

      -addr string
        	address to listen on (env NOTES_ADDR) (default "localhost:9090")

Remove `NOTES_ADDR` when you are done, as shown above, or the next examples will listen on
port 9090.

::: warn
Never put a password or a secret key in the code, or in a default value. Anyone with the
program file can find it. Settings like that come from an environment variable or a file that
only the right people can read.
:::

## Homework

Homework starters are in `exercises/47/homework/`. Each one runs as it is. Both problems
are single files, run from your `Go` folder.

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
:::

Stuck or done? Open the [homework solutions page](47-logging-config-shipping-solutions.html).

The chapter continues in [47a. A server that stops cleanly](47a-stopping-cleanly.html).
