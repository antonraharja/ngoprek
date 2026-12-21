# 48a. Interfaces and a thin main — Homework solutions

The solutions are in `exercises/48/homework/solutions/`, one folder each, with the same
names as the starters. `cd` into a folder, and run its commands from there. Go back up to
your `Go` folder afterwards with `cd ../../../../..` from a solution, or `cd ../../../..` from a
starter.

## Problem 1 — A thin main

**Problem.** Move the work out of `main` into `run(args, out) error`, and test it.

**How to think about it.** Go through the old `main` line by line and ask: does this
need the real world? Reading `os.Args`, writing to `os.Stdout` and `os.Stderr`, and
calling `os.Exit` do. Everything else moves to `run`, with three changes. The flags come
from a `flag.NewFlagSet`, parsed from `args`. `fmt.Printf` becomes `fmt.Fprintf(out, ...)`.
Each `fmt.Fprintln(os.Stderr, ...)` and `os.Exit(1)` pair becomes one `return` with an
error. The `convert: ` in front moves to `main`, so it is written once.

For the tests, a `bytes.Buffer` is the `out`. A table of arguments and the expected
output covers the good cases. A list of arguments that must fail covers the rest.

**Worked solution.**

```go
func main() {
	err := run(os.Args[1:], os.Stdout)
	if err != nil {
		fmt.Fprintln(os.Stderr, "convert:", err)
		os.Exit(1)
	}
}

// run does the work. It writes the result to out, and returns every problem
// as an error for main to print.
func run(args []string, out io.Writer) error {
	flags := flag.NewFlagSet("convert", flag.ExitOnError)
	to := flags.String("to", "f", "convert to c (Celsius) or f (Fahrenheit)")
	flags.Parse(args)

	if flags.NArg() != 1 {
		return errors.New("give one temperature, like 21.5")
	}
	value, err := strconv.ParseFloat(flags.Arg(0), 64)
	if err != nil {
		return fmt.Errorf("%q is not a number", flags.Arg(0))
	}

	switch *to {
	case "f":
		fmt.Fprintf(out, "%.1f C is %.1f F\n", value, value*9/5+32)
	case "c":
		fmt.Fprintf(out, "%.1f F is %.1f C\n", value, (value-32)*5/9)
	default:
		return fmt.Errorf("-to must be c or f, not %q", *to)
	}
	return nil
}
```

`main_test.go`:

```go
func TestRun(t *testing.T) {
	tests := []struct {
		args []string
		want string
	}{
		{[]string{"100"}, "100.0 C is 212.0 F\n"},
		{[]string{"-to", "f", "0"}, "0.0 C is 32.0 F\n"},
		{[]string{"-to", "c", "212"}, "212.0 F is 100.0 C\n"},
		// "--" ends the flags, so that -40 is read as a number.
		{[]string{"--", "-40"}, "-40.0 C is -40.0 F\n"},
	}
	for _, tt := range tests {
		var out bytes.Buffer
		err := run(tt.args, &out)
		if err != nil {
			t.Errorf("run(%q) gave error %v", tt.args, err)
			continue
		}
		if out.String() != tt.want {
			t.Errorf("run(%q) wrote %q, want %q", tt.args, out.String(), tt.want)
		}
	}
}

func TestRunErrors(t *testing.T) {
	tests := [][]string{
		{},
		{"1", "2"},
		{"warm"},
		{"-to", "k", "5"},
	}
	for _, args := range tests {
		var out bytes.Buffer
		err := run(args, &out)
		if err == nil {
			t.Errorf("run(%q) gave no error", args)
		}
		if out.Len() != 0 {
			t.Errorf("run(%q) wrote %q after an error", args, out.String())
		}
	}
}
```

The program works as before:

```bash
go run ./cmd/convert -to c 212
```

Output:

    212.0 F is 100.0 C

```bash
go run ./cmd/convert warm
```

Output:

    convert: "warm" is not a number
    exit status 1

```bash
go test ./...
```

Output:

    ok  	tempconv/cmd/convert	0.003s

The tests do not check a bad flag such as `-x`. With `flag.ExitOnError`, the flag set
calls `os.Exit` itself, which would end the whole test run. That is a fair trade for a
small tool: the flag package's own messages are already right.

**Common mistakes.**

- Keeping `flag.String` and `flag.Parse`. They read `os.Args`, not `args`, so every test
  sees the test program's own command line. And the second call to `run` crashes with
  `flag redefined: to`.
- A test case `{"-to", "f", "-40"}`. The flag set reads `-40` as a flag, prints
  `flag provided but not defined: -40`, and exits the test run. `--` ends the flags,
  which is also how a user would type it: `go run ./cmd/convert -- -40`.
- Leaving a `fmt.Println` in `run`. The test passes `out`, but the text goes to the
  screen, and the test sees an empty buffer.
- Writing `"convert: "` into the error messages as well as in `main`. The message then
  says `convert: convert: ...`.

## Problem 2 — A clock you can set

**Problem.** Let a test choose the time that `greet` sees.

**How to think about it.** This is the store of Chapter 48a, smaller. `greet` needs one
thing from a clock, the time now, so its interface has one method, and it is declared in
`greet`, the package that uses it. `Greeting` asks `g.clock` instead of calling
`time.Now()`. The real clock is a small type in `cmd/hello` whose `Now` returns
`time.Now()`. The fake is a struct with a `time.Time` field that its `Now` returns, so
each row of the test makes its own, with `time.Date` from Chapter 35. The times in the
table sit on the edges, 11:59 and 12:00, 17:59 and 18:00, where a `<` written as `<=`
would show.

**Worked solution.** In `internal/greet/greet.go`:

```go
// Clock is what a Greeter needs from a clock: the time now.
type Clock interface {
	Now() time.Time
}

// Greeter makes greetings with the time from its clock. Make one with New.
type Greeter struct {
	clock Clock
}

// New returns a Greeter that asks this clock for the time.
func New(clock Clock) *Greeter {
	return &Greeter{clock: clock}
}

// Greeting returns "Good morning, <name>." before 12:00, "Good afternoon,
// <name>." before 18:00, and "Good evening, <name>." from 18:00.
func (g *Greeter) Greeting(name string) string {
	hour := g.clock.Now().Hour()
	switch {
	case hour < 12:
		return "Good morning, " + name + "."
	case hour < 18:
		return "Good afternoon, " + name + "."
	default:
		return "Good evening, " + name + "."
	}
}
```

In `cmd/hello/main.go`:

```go
	g := greet.New(systemClock{})
	fmt.Println(g.Greeting(*name))
}

// systemClock is the real clock: it satisfies greet.Clock.
type systemClock struct{}

func (c systemClock) Now() time.Time {
	return time.Now()
}
```

In `internal/greet/greet_test.go`:

```go
// fakeClock is a clock that always says the same time.
type fakeClock struct {
	now time.Time
}

func (c fakeClock) Now() time.Time {
	return c.now
}

func TestGreeting(t *testing.T) {
	tests := []struct {
		hour, minute int
		want         string
	}{
		{8, 0, "Good morning, Keiko."},
		{11, 59, "Good morning, Keiko."},
		{12, 0, "Good afternoon, Keiko."},
		{17, 59, "Good afternoon, Keiko."},
		{18, 0, "Good evening, Keiko."},
	}
	for _, tt := range tests {
		clock := fakeClock{now: time.Date(2026, 11, 26, tt.hour, tt.minute, 0, 0, time.UTC)}
		got := New(clock).Greeting("Keiko")
		if got != tt.want {
			t.Errorf("at %02d:%02d, Greeting = %q, want %q", tt.hour, tt.minute, got, tt.want)
		}
	}
}
```

```bash
go test ./...
go run ./cmd/hello -name Keiko
```

Output:

    ?   	hello/cmd/hello	[no test files]
    ok  	hello/internal/greet	0.003s
    Good afternoon, Keiko.

The greeting is the one for the time when you run it. The tests give the same result at
any time of day.

**Common mistakes.**

- Giving the fake a pointer receiver, `func (c *fakeClock) Now()`, and passing
  `fakeClock{...}` without `&`. Go stops with an error that ends in
  `fakeClock does not implement Clock (method Now has pointer receiver)`. Use a value
  receiver, or pass `&fakeClock{...}`.
- Adding the clock but still calling `time.Now()` inside `Greeting`. The tests then pass
  at some hours and fail at others, depending on when you run them. A test that depends
  on the real clock is the problem this exercise removes.

## Challenge — A fake store

**Problem.** Let `internal/web` take any store with the right methods, and test it with
fakes, including one that fails.

**How to think about it.** Look at what `web` really calls on the store: `List` and
`Add`, nothing else. Those two methods, with the same signatures as in `store.File`,
make the interface. It goes in `web`, the package that uses it. Then change the type of
the field and of `New`'s parameter from `*store.File` to `Store`. The handlers do not
change at all, because they only call the two methods. `main` does not change either:
`*store.File` has both methods, so it is still accepted.

`web` no longer needs to import `store`, so delete that import. The tests can then have
a memory store and a failing store, as in Chapter 48a.

**Worked solution.** In `internal/web/web.go`:

```go
// Store is what this package needs from a store. store.File has these
// methods, and so do the fakes in the tests.
type Store interface {
	List() []score.Score
	Add(sc score.Score) error
}

// App holds what the handlers need. Make one with New.
type App struct {
	store  Store
	logger *slog.Logger
}

// New returns an App that uses this store and logger.
func New(s Store, logger *slog.Logger) *App {
	return &App{store: s, logger: logger}
}
```

In `internal/web/web_test.go`:

```go
// memoryStore keeps scores in a slice. Each test makes its own, so it needs
// no mutex.
type memoryStore struct {
	scores []score.Score
}

func (m *memoryStore) List() []score.Score {
	return slices.Clone(m.scores)
}

func (m *memoryStore) Add(sc score.Score) error {
	m.scores = append(m.scores, sc)
	return nil
}

// failingStore is a store whose Add always fails, like a full disk.
type failingStore struct {
	memoryStore
}

func (f *failingStore) Add(sc score.Score) error {
	return errors.New("disk full")
}
```

and the new test:

```go
func TestSaveFails(t *testing.T) {
	handler := newTestHandler(&failingStore{})

	response := send(handler, "POST", "/api/scores", `{"player": "Keiko", "points": 40}`)
	if response.Code != http.StatusInternalServerError {
		t.Errorf("status %d, want 500", response.Code)
	}
	if !strings.Contains(response.Body.String(), "could not be saved") {
		t.Errorf("the body is %s", response.Body)
	}
}
```

`newTestHandler` makes an `App` with the given store and a logger to `io.Discard`.
`TestAddThenList` uses `&memoryStore{}` in place of the file, and the solution adds
`TestBadScore`, which checks that a player with no name gets 400 and is not saved.

```bash
go test ./...
```

Output:

    ?   	scores/cmd/scores	[no test files]
    ?   	scores/internal/score	[no test files]
    ?   	scores/internal/store	[no test files]
    ok  	scores/internal/web	0.005s

**Common mistakes.**

- Declaring the interface in `internal/store`. It works, but `web` then imports `store`
  only for the interface, and every new method in the store tempts you to add it there.
  The package that uses it knows best what it needs.
- Putting every method of `store.File` in the interface, including ones `web` never calls.
  Each fake must then write them all.
- Giving the fake a value receiver for `List` and a pointer receiver for `Add`, then
  passing `memoryStore{}` without `&`. Go stops with an error that ends in
  `memoryStore does not implement Store (method Add has pointer receiver)`. Pass
  `&memoryStore{}`.
- Writing `Add` in the fake with another signature, such as `Add(sc score.Score)` with no
  error. The fake then does not satisfy `Store`, and the error says which method is wrong.

## Done?

You can now lay out a program as a module with `cmd/` and `internal/`, give each package
one job, pass in what it needs, and test each part with fakes. That is everything the
final project needs. Go on to the [Final project: Expense Tracker](project-09-expense-tracker.html),
which brings together all of Part 10.
