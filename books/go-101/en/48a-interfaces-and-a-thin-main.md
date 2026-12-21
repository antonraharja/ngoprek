# 48a. Interfaces and a thin main

Chapter 48 split the notes server into `cmd/notes` and three packages in `internal`, and
handed the web side what it needs through `web.New`. This page finishes the split. It
shows why `web` takes an interface for its store, and how a test can then use a fake
one; how to keep `main` thin, so that the rest of the program can be tested; and how to
run, test and build the whole module. It ends with habits for splitting your own
programs.

## Interfaces where they are used

The field `store` in `App` does not have the type `*store.File`. It has the type `Store`,
an interface that `internal/web` declares for itself:

```go
// Store is what the web side needs from a store. store.File has these
// methods, and so does the memory store in the tests.
type Store interface {
	All() []note.Note
	Add(n note.Note) (note.Note, error)
}
```

Chapter 29 showed that a type satisfies an interface just by having its methods. It does
not have to say so. `store.File` has `All` and `Add`, so a `*store.File` can be passed to
`web.New`, although `internal/store` has never heard of `web.Store`. That is why `web`
does not need to import `store` at all.

The interface is declared **where it is used**, in the package that needs a store, and
not in the package that has one. It lists only the methods that `web` calls. If
`store.File` gets a `Delete` method later, `web.Store` does not change, and nothing in
`web` has to. A small interface is also easy to fake.

That is the payoff. `internal/web/web_test.go` has two stores of its own, with no file at
all:

```go
// memoryStore keeps notes in a slice. It has the methods of Store, so the
// tests need no file. Each test makes its own, so it needs no mutex.
type memoryStore struct {
	notes []note.Note
}

func (m *memoryStore) All() []note.Note {
	return slices.Clone(m.notes)
}

func (m *memoryStore) Add(n note.Note) (note.Note, error) {
	n.ID = len(m.notes) + 1
	m.notes = append(m.notes, n)
	return n, nil
}

// brokenStore is a memoryStore whose Add always fails, like a full disk. It
// embeds memoryStore for All, and has its own Add.
type brokenStore struct {
	memoryStore
}

func (b *brokenStore) Add(n note.Note) (note.Note, error) {
	return note.Note{}, errors.New("disk full")
}
```

A store that stands in for the real one in a test is called a **fake**. `brokenStore`
uses embedding from Chapter 29: it gets `All` from `memoryStore`, and its own `Add` wins
over the embedded one. With it, a test can check what happens when saving fails, which
is very hard to arrange with a real disk:

```go
func TestSaveFails(t *testing.T) {
	handler := newTestHandler(t, &brokenStore{})

	response := postNote(handler, "buy milk")
	if response.Code != http.StatusInternalServerError {
		t.Errorf("status = %d, want 500", response.Code)
	}
}
```

`newTestHandler` calls `New` with the given store and a logger that writes to
`io.Discard`, a writer that throws everything away, so the test output stays clean.
`postNote` sends the form with `httptest`. Each test makes its own `App`, so no test can
change what another one sees.

::: note
A package that uses an interface may still import the package of the real type for
other things. The Expense Tracker's `web` package imports `store` to compare errors with
`store.ErrNotFound`. That is fine, as long as the arrow points one way: `store` never
imports `web`.
:::

## A thin main

The last package is `cmd/notes`. Its job is to connect the parts, and it does as little
as possible in `main` itself:

```go
func main() {
	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt)
	err := run(ctx, os.Args[1:], os.Stdout)
	stop()

	if err != nil {
		fmt.Fprintln(os.Stderr, "notes:", err)
		os.Exit(1)
	}
}
```

`main` does the things that only make sense in a real program: it reads the real command
line, writes to the real standard output, catches Ctrl+C, and exits with a code. All the
rest is in `run`, which gets those things as arguments: a context, the arguments without
the program's name, and an `io.Writer` to print to. A test can call `run` with its own
values. `run` begins:

```go
func run(ctx context.Context, args []string, out io.Writer) error {
	flags := flag.NewFlagSet("notes", flag.ExitOnError)
	addr := flags.String("addr", envOr("NOTES_ADDR", "localhost:8080"),
		"address to listen on (env NOTES_ADDR)")
	dataFile := flags.String("file", envOr("NOTES_FILE", "notes.json"),
		"file to keep the notes in (env NOTES_FILE)")
	logLevel := flags.String("log-level", envOr("NOTES_LOG_LEVEL", "info"),
		"debug, info, warn or error (env NOTES_LOG_LEVEL)")
	logFormat := flags.String("log-format", envOr("NOTES_LOG_FORMAT", "text"),
		"text or json (env NOTES_LOG_FORMAT)")
	showVersion := flags.Bool("version", false, "print the version and stop")
	flags.Parse(args)

	if *showVersion {
		fmt.Fprintln(out, "notes", version)
		return nil
	}
```

The flags are in a `flag.NewFlagSet` from Chapter 32, parsed from `args`. `flag.String`
and `flag.Parse` use one set that belongs to the whole program, which is a package-level
variable too: a test that called `run` twice would define `-addr` twice, and the program
would crash with the message `flag redefined: addr`. A set of its own for each call avoids that.

The rest of `run` connects the parts, in the order of the arrows, bottom first:

```go
logger, err := newLogger(*logFormat, *logLevel)
if err != nil {
	return err
}
notes, err := store.Open(*dataFile)
if err != nil {
	return fmt.Errorf("could not load the notes: %w", err)
}
app, err := web.New(notes, logger, version)
if err != nil {
	return fmt.Errorf("could not read the template: %w", err)
}
```

`web.New(notes, ...)` is where the real store goes in. Then `run` makes the
`http.Server` with the four time limits, and hands it to `serve`, which holds the
clean-stop code from Chapter 47a. `envOr`, `parseLevel` and `newLogger` are in a second
file, `cmd/notes/settings.go`. A `package main` can have several files, as Chapter 25
showed, and a long one should.

Because `run` takes its arguments and its writer, `cmd/notes/main_test.go` can test it:

```go
func TestVersion(t *testing.T) {
	var out bytes.Buffer
	err := run(context.Background(), []string{"-version"}, &out)
	if err != nil {
		t.Fatalf("run gave error %v", err)
	}
	if out.String() != "notes dev\n" {
		t.Errorf("run printed %q, want \"notes dev\\n\"", out.String())
	}
}
```

A `bytes.Buffer` is an `io.Writer` that keeps what is written to it, so the test can
read what `run` printed. A second test checks that a bad `-log-format`, a bad
`-log-level` and a broken data file each make `run` return an error.

## Running it

Everything runs from the module's top folder:

```bash
cd exercises/48/02-notes
go vet ./...
go test ./...
```

Output:

    ok  	notes/cmd/notes	0.015s
    ok  	notes/internal/note	0.004s
    ok  	notes/internal/store	0.006s
    ok  	notes/internal/web	0.011s

```bash
go run ./cmd/notes
```

Output:

    time=2026-11-26T10:20:31.118+07:00 level=INFO msg="server starting" addr=localhost:8080 file=notes.json notes=0 version=dev

To test only one package, name its folder: `go test ./internal/web`. To ship it, build
the program's folder, with the version as in Chapter 47b:

Windows:

```bash
go build -ldflags "-s -w -X main.version=1.0.0" -o notes.exe ./cmd/notes
```

Ubuntu:

```bash
go build -ldflags "-s -w -X main.version=1.0.0" -o notes ./cmd/notes
```

`-X main.version` still works: whatever the folder, a program's package is always called
`main`. Go back up to your `Go` folder with `cd ../../..` when you are done.

::: try-this
In `exercises/48/02-notes/internal/web/web.go`, change `http.StatusInternalServerError` in
`handleAdd` to `http.StatusBadRequest`, and run `go test ./...`. Only one test fails, and
only in one package. Put it back.
:::

## How to split your own programs

There is no single right layout, but these habits will take you a long way:

- **Start with one package.** Split when a file gets long, or when you want to test a part
  on its own. A twenty-line program needs no `internal`.
- **Split by job, not by kind.** `note`, `store` and `web` each do one thing. Folders
  called `models`, `helpers` or `utils` collect unrelated code, and soon everything
  imports them.
- **Keep the rules at the bottom.** The package with the rules imports nothing of yours,
  and knows nothing about files, the web or the command line.
- **Pass dependencies in.** No package-level variables for things that change, or that a
  test would want to replace. Put them in a struct made by `New`.
- **Declare interfaces where they are used**, with only the methods that are called.
- **Keep `main` thin.** It reads the real world, calls `run`, and exits. `run` can be
  tested.

The final project builds the Expense Tracker this way, with one program,
`cmd/expenses`, and three packages: `internal/expense` for the rules, `internal/store`
for the file, and `internal/web` for the page and the API.

## Homework

Each homework is a folder with its own `go.mod`, in `exercises/48/homework/`. `cd` into
it, and run the commands from there: `go run ./cmd/<name>`, `go test ./...` and
`go vet ./...`. Each starter runs as it is.

::: homework
### Problem 1 — A thin main

Folder: `exercises/48/homework/02-thin-main/`. `cmd/convert/main.go` converts
temperatures, and prints errors and exits in three places. Move the work to
`run(args []string, out io.Writer) error`, with a `flag.NewFlagSet`, so that `main` only
calls `run`, and prints `convert: ` and the error if there is one. Then write tests for
`run` in `main_test.go`: some that convert, and some that must give an error.

### Problem 2 — A clock you can set

Folder: `exercises/48/homework/05-fake-clock/`. `internal/greet` says good morning, good
afternoon or good evening, and reads the time itself with `time.Now()`, so its test can
only check the parts of the greeting that do not depend on the time. Declare an
interface `Clock` in `internal/greet`, with one method, `Now() time.Time`, and a struct
`Greeter`, made by `New(clock Clock)`, whose method `Greeting` asks its clock. In
`cmd/hello`, give it a real clock. In the test, give it a fake clock that always says the
same time, and check the whole greeting at 08:00, 11:59, 12:00, 17:59 and 18:00.

### Challenge — A fake store

Folder: `exercises/48/homework/04-fake-store/`. `internal/web` takes a `*store.File`, so
its test needs a real file, and nothing can test what happens when saving fails. Declare a
`Store` interface in `internal/web` with only the methods it uses, and let `App` and `New`
take it. In the test, replace the file store with a memory store, and add a test with a
store whose `Add` always fails: the API must answer 500 with an error.
:::

Stuck or done? Open the [homework solutions page](48a-interfaces-and-a-thin-main-solutions.html).

That is the end of Chapter 48. Next is the [Final project: Expense Tracker](project-09-expense-tracker.html).
