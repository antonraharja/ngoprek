# 48. Structuring a larger program

The notes server at the end of Chapter 47b works, and it is ready to ship. It is also one
`main.go` of more than three hundred lines, in one package. Everything can see
everything: any function can change the package-level variables `store` and `pages`, and
the tests of Chapter 45b had to replace such a variable before each test. A program that
keeps growing like that gets hard to read, hard to test, and easy to break.

Chapter 25 showed how to split code into packages. This chapter shows how to split a
*real* program: which packages to make, what goes where, and how the parts get what they
need without package-level variables. It splits the notes server, and adds no new
features. Chapter 48a finishes the job, with interfaces, a `main` that can be tested,
and the tests. The final project, the Expense Tracker, uses exactly this layout.

## One module, several programs

A module can hold more than one program. Each program is a `package main`, and since a
folder is one package, each one needs a folder of its own. By convention, those folders
are inside a folder called `cmd`, and the packages that the programs share are inside a
folder called `internal`. This is `exercises/48/01-layout/`:

    01-layout/
        go.mod
        cmd/
            hello/
                main.go
            goodbye/
                main.go
        internal/
            greet/
                greet.go
                greet_test.go

`go.mod` names the module `layout`. `internal/greet/greet.go` is an ordinary package:

```go
// Hello returns a greeting for name.
func Hello(name string) string {
	return "Hello, " + clean(name) + "!"
}

// Goodbye returns a farewell for name.
func Goodbye(name string) string {
	return "Goodbye, " + clean(name) + "."
}
```

`clean` is a private helper that trims the name, and uses `friend` when it is empty.
`cmd/hello/main.go` imports the package with the module name, then the folders:

```go
import (
	"flag"
	"fmt"

	"layout/internal/greet"
)

func main() {
	name := flag.String("name", "", "who to greet")
	flag.Parse()

	fmt.Println(greet.Hello(*name))
}
```

`cmd/goodbye/main.go` is the same, with `greet.Goodbye`. Your own imports go in a
separate group under the standard library ones, which makes them easy to spot.

Every command runs from the top folder of the module, the one with `go.mod`. To run a
program, give `go run` the path of its folder, starting with `./`:

```bash
cd exercises/48/01-layout
go run ./cmd/hello -name Keiko
```

Output:

    Hello, Keiko!

```bash
go run ./cmd/goodbye
```

Output:

    Goodbye, friend.

The `./` matters. Without it, `go run cmd/hello` looks for a package called `cmd/hello`
in the standard library, and stops with an error containing `is not in std`.

`./...` means "this folder and every folder below it", so one command tests, or checks,
every package in the module:

```bash
go test ./...
```

Output:

    ?   	layout/cmd/goodbye	[no test files]
    ?   	layout/cmd/hello	[no test files]
    ok  	layout/internal/greet	0.002s

```bash
go vet ./...
```

The test times will be different for you. `go vet` prints nothing when it finds nothing.
`go build` takes the folder of the program too:

Windows:

```bash
go build -o hello.exe ./cmd/hello
```

Ubuntu:

```bash
go build -o hello ./cmd/hello
```

Without `-o`, the program is named after the folder: `hello.exe` on Windows, `hello` on
Ubuntu. That is one reason to put each program in `cmd/<its name>`: the folder name becomes
the program's name. Go back up to your `Go` folder with `cd ../../..` when you are done.

## What internal means

Chapter 25 showed one wall: a name with a lower case first letter cannot be used outside
its package. `internal` is a second wall, around a group of packages. **A package inside
a folder called `internal` can only be imported by code in the folder that holds
`internal`, and the folders below it.** Here, that is everything in `01-layout`. Code in
any other module that tries to import `layout/internal/greet` is refused with
`use of internal package layout/internal/greet not allowed`.

So the two walls do different jobs:

- A **capital letter** lets other packages use a name. `greet.Hello` must be exported, or
  `cmd/hello` could not call it.
- **`internal`** says that those packages are other packages *of this program*, not of
  the world. You can rename `Hello`, or change what it takes, and only code in your own
  module can be affected, which you can fix in the same change.

Put every package of an application in `internal`, unless you mean to share it with
other people's programs.

::: try-this
Add a third program to `exercises/48/01-layout`: `cmd/both/main.go`, which prints both
the greeting and the farewell. Run it with `go run ./cmd/both`.
:::

## Splitting the notes server

`exercises/48/02-notes/` is the notes server from Chapter 47b, split up. It does the same
things, with the same settings, but its stylesheet is left out, to keep it short. The
module is called `notes`:

    02-notes/
        go.mod
        cmd/
            notes/
                main.go
                main_test.go
                settings.go
        internal/
            note/
                note.go
                note_test.go
            store/
                store.go
                store_test.go
            web/
                web.go
                web_test.go
                templates/
                    home.html

Each package has one job, and knows nothing about the jobs of the others:

| Package | Its job | Imports |
|---------|---------|---------|
| `internal/note` | The rules: what a valid note is. | None of yours. |
| `internal/store` | Keeping notes in a JSON file, safely from many requests. | `note` |
| `internal/web` | The page and the JSON list. | `note` |
| `cmd/notes` | The settings, the logger, starting and stopping the server. | `store` and `web` |

Drawn as a picture, each arrow means "imports":

```flowchart
N main action 0 1 cmd/notes
N web action 1 0 internal/web
N store action 1 2 internal/store
N note action 2 1 internal/note
E main web
E main store
E web note
E store note
```

The arrows only go down. `note` is at the bottom, and imports nothing of yours, so it is
the easiest to test, and it could be used by a terminal program with no change, as the
`guestbook` package was in the Guestbook project. `cmd/notes` is at the top, and is the
only package that knows all the others. Its job is to connect them.

Arrows that go round in a circle are not allowed at all. If `store` imported `web` while
`web` imported `store`, Go would stop with an error that ends in `import cycle not allowed`.
When two packages seem to need each other, the shared part usually belongs in a third
package below both, as `note` is here.

### The rules: internal/note

This package holds the `Note` type and the check that every new note goes through. This
is `internal/note/note.go`, without its imports:

```go
// MaxLength is the most characters a note can have.
const MaxLength = 200

// Note is one note. The JSON tags give the names used in the file and by the
// API.
type Note struct {
	ID      int       `json:"id"`
	Text    string    `json:"text"`
	Created time.Time `json:"created"`
}

// New trims and checks the text, and returns a note without an ID. The store
// gives it an ID when it is added. The errors are meant for people to read.
func New(text string, created time.Time) (Note, error) {
	text = strings.TrimSpace(text)
	if text == "" {
		return Note{}, errors.New("the note is empty")
	}
	if utf8.RuneCountInString(text) > MaxLength {
		return Note{}, fmt.Errorf("the note can have at most %d characters", MaxLength)
	}
	return Note{Text: text, Created: created}, nil
}
```

`New` takes the time as an argument, and does not call `time.Now` itself. That keeps it
predictable, so `note_test.go` can check its result with `==`.

The package name is part of every name outside it: `note.Note`, `note.New`,
`note.MaxLength`. So the names inside it are short, and do not repeat the package name.
`note.NewNote` would say "note" twice.

### The file: internal/store

`internal/store/store.go` is the `noteStore` from Chapter 47b, renamed:

```go
// File is a store saved to a JSON file. Make one with Open.
type File struct {
	mu       sync.Mutex // protects notes and the file
	filename string
	notes    []note.Note
}
```

Outside the package, it reads `store.File` and `store.Open(filename)`. It has two
methods, `All() []note.Note` and `Add(n note.Note) (note.Note, error)`, with the same
bodies as before. The fields have lower case names, so no other package can touch the
notes without going through the methods and their mutex. Chapter 44 made that a rule
that you had to remember. Now Go enforces it.

### The web: internal/web

In Chapter 47b, the handlers used two package-level variables, `store` and `pages`. A
package-level variable is shared by everything in the program, and only one of it
exists. In a test, you have to set it before each test, and remember to. Two servers with
different stores in one program are impossible.

`internal/web` has no package-level variables, apart from the embedded template, which
never changes. Everything the handlers need is in a struct, and they are its methods.
This is the top of `internal/web/web.go`:

```go
// App holds what the handlers need. Make one with New.
type App struct {
	store   Store
	logger  *slog.Logger
	version string
	page    *template.Template
}

// New reads the embedded template and returns an App that uses this store and
// logger. The version is shown at the bottom of the page.
func New(store Store, logger *slog.Logger, version string) (*App, error) {
	page, err := template.ParseFS(templateFiles, "templates/home.html")
	if err != nil {
		return nil, err
	}
	return &App{store: store, logger: logger, version: version, page: page}, nil
}

// Handler returns every route, wrapped so that each request is logged.
func (a *App) Handler() http.Handler {
	mux := http.NewServeMux()
	mux.HandleFunc("GET /{$}", a.handleHome)
	mux.HandleFunc("POST /notes", a.handleAdd)
	mux.HandleFunc("GET /api/notes", a.handleList)
	return a.logRequests(mux)
}
```

This is called **passing dependencies**: whatever a part depends on, its store, its
logger, its settings, is handed to it through `New`, and not found in a global variable.
Look at what `New` takes, and you know everything the web side uses. Nothing is hidden.

`a.handleHome` is a method used as a value. It is a function that already knows its
`a`, so the router can call it like any handler, and inside it, `a.store` and `a.logger`
are there:

```go
func (a *App) handleAdd(w http.ResponseWriter, r *http.Request) {
	n, err := note.New(r.FormValue("text"), time.Now())
	if err != nil {
		a.showHome(w, http.StatusBadRequest, err.Error())
		return
	}

	added, err := a.store.Add(n)
	if err != nil {
		a.logger.Error("save failed", "err", err)
		http.Error(w, "The note could not be saved.", http.StatusInternalServerError)
		return
	}
	a.logger.Info("note added", "id", added.ID)

	http.Redirect(w, r, "/", http.StatusSeeOther)
}
```

`Handler` returns an `http.Handler`, so `cmd/notes` can put it in its `http.Server`, and
a test can call it with `httptest`, as in Chapter 45b. `a.logRequests(mux)` is the wrapper
from "Wrapping a handler" in Chapter 47a, written as a method so that it can use `a.logger`.

`App` has one more thing to explain. Its field `store` does not have the type
`*store.File`, but `Store`. Chapter 48a shows why, and finishes the split with a thin
`main` and the tests.

## Homework

Each homework is a folder with its own `go.mod`, in `exercises/48/homework/`. `cd` into
it, and run the commands from there: `go run ./cmd/<name>`, `go test ./...` and
`go vet ./...`. Each starter runs as it is.

::: homework
### Problem 1 — Word tools

Folder: `exercises/48/homework/01-word-tools/`. `cmd/topwords/main.go` counts words and
prints the top three, all in `package main`. Move `countWords` and `topWords` into
`internal/words`, as `Count` and `Top`, and the text as `Sample`, so that `main` only
calls them and prints. Then add a second program, `cmd/longest`, that prints the longest
word in the same text, with a new function `words.Longest`.

### Problem 2 — Pass it in

Folder: `exercises/48/homework/03-pass-it-in/`. Run `go test ./...` first: one test fails,
because both tests share one visitor count, a package-level variable in
`internal/web/web.go`. Replace the variables with the fields of a struct `App`, made by
`New(logger, greeting)`, and make the handler and its helper methods. Update the tests
and `cmd/visits/main.go`, and add a test that shows two `App`s count separately.
:::

Stuck or done? Open the [homework solutions page](48-structuring-a-program-solutions.html).

The chapter continues in [48a. Interfaces and a thin main](48a-interfaces-and-a-thin-main.html).
