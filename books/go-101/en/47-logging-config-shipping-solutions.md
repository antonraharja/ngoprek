# 47. Logging and settings — Homework solutions

The solution files are in `exercises/47/homework/solutions/`. Run them from your `Go`
folder, as usual. In the outputs, the times will be yours.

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

```bash
go run exercises/47/homework/solutions/01-log-it.go
```

Output:

    time=2026-11-26T10:15:04.512+07:00 level=INFO msg=ok sensor=kitchen celsius=24
    time=2026-11-26T10:15:04.512+07:00 level=WARN msg="too hot" sensor=attic celsius=35
    time=2026-11-26T10:15:04.512+07:00 level=ERROR msg="broken sensor" sensor=garden celsius=-99
    time=2026-11-26T10:15:04.512+07:00 level=INFO msg=ok sensor=garage celsius=18
    4 readings, 2 problems

`ok` has no quotes, because it has no space. With `-json -debug`:

```bash
go run exercises/47/homework/solutions/01-log-it.go -json -debug
```

The first two lines.

Output:

    {"time":"2026-11-26T10:15:04.5127316+07:00","level":"DEBUG","msg":"checking","sensor":"kitchen"}
    {"time":"2026-11-26T10:15:04.5127316+07:00","level":"INFO","msg":"ok","sensor":"kitchen","celsius":24}

Add `2> log.txt` to the command, through `cmd /c` on Windows as in the chapter, and only
the summary stays on the screen.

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
greets. Some runs in one terminal window:

```bash
go run exercises/47/homework/solutions/02-greeter-config.go
```

Output:

    Hello, friend!

Windows:

```bash
$env:GREET_NAME = "Arif"
$env:GREET_TIMES = "2"
go run exercises/47/homework/solutions/02-greeter-config.go
```

Ubuntu:

```bash
export GREET_NAME=Arif
export GREET_TIMES=2
go run exercises/47/homework/solutions/02-greeter-config.go
```

Output:

    Hello, Arif!
    Hello, Arif!

```bash
go run exercises/47/homework/solutions/02-greeter-config.go -name Keiko -times 3
```

Output:

    Hello, Keiko!
    Hello, Keiko!
    Hello, Keiko!

Windows:

```bash
$env:GREET_TIMES = "two"
go run exercises/47/homework/solutions/02-greeter-config.go
```

Ubuntu:

```bash
export GREET_TIMES=two
go run exercises/47/homework/solutions/02-greeter-config.go
```

Output:

    Error: GREET_TIMES must be a whole number, not "two"
    exit status 1

```bash
go run exercises/47/homework/solutions/02-greeter-config.go -times 11
```

Output:

    Error: GREET_TIMES must be a whole number, not "two"
    exit status 1

The last run shows a choice: a broken `GREET_TIMES` is an error even when `-times` is
given. It is wrong either way, and saying so early is better than hiding it. Remove both
variables, with `Remove-Item Env:GREET_NAME, Env:GREET_TIMES` on Windows or
`unset GREET_NAME GREET_TIMES` on Ubuntu, and `-times 11` gives
`Error: times must be from 1 to 10, not 11`.

**Common mistakes.**

- Checking the range before `flag.Parse`. Only the environment value is checked, and
  `-times 50` gets through.
- Ignoring the error from `strconv.Atoi` and using 0. A typing mistake in the variable
  then turns into "greet nobody", with no message.
- Using `os.Getenv` and treating `""` as "not set". That works in PowerShell, which removes a
  variable set to `""`. On Ubuntu a variable can be set and empty, and then
  `Getenv` cannot tell it from a missing one. `LookupEnv` tells the two apart, and you
  decide.

## Done?

Your programs can now write a log at the level you choose, as text or JSON, and take
their settings from flags and environment variables. Chapter 47 continues in
[47a. A server that stops cleanly](47a-stopping-cleanly.html), which protects a server
from slow clients and stops it without cutting off a request.
