# 48. Structuring a larger program — Homework solutions

The solutions are in `exercises/48/homework/solutions/`, one folder each, with the same
names as the starters. `cd` into a folder, and run its commands from there. Go back up to
your `Go` folder afterwards with `cd ../../../../..` from a solution, or `cd ../../../..` from a
starter.

## Problem 1 — Word tools

**Problem.** Move the word functions out of `package main` into a package of their own,
and add a second program that uses the same package.

**How to think about it.** Three steps. First, move the code: the two functions and the
text go into `internal/words/words.go`, with capital letters, because `cmd/topwords` is
another package now. The package is called `words`, so the names inside can be short:
`words.Count` reads better than `words.CountWords`. Second, `main` imports
`wordtools/internal/words`, the module name then the folders, and calls them. Run it, and
the output must not change. Third, the new program gets its own folder under `cmd`,
because a folder is one package and holds only one `main`.

**Worked solution.** `internal/words/words.go` has the two old functions with new names,
and these:

```go
// Sample is the text that both programs use.
const Sample = "the quick cat sat on the mat and the dog sat on the cat"
```

```go
// Longest returns the longest word in text. When two are equally long, the
// first one wins. A text with no words gives "".
func Longest(text string) string {
	longest := ""
	for _, word := range strings.Fields(text) {
		if len(word) > len(longest) {
			longest = word
		}
	}
	return longest
}
```

`cmd/topwords/main.go` is now only this:

```go
import (
	"fmt"

	"wordtools/internal/words"
)

func main() {
	counts := words.Count(words.Sample)
	for _, word := range words.Top(counts, 3) {
		fmt.Printf("%-5s %d\n", word, counts[word])
	}
}
```

and `cmd/longest/main.go`, with the same imports:

```go
func main() {
	word := words.Longest(words.Sample)
	fmt.Printf("Longest word: %s (%d letters)\n", word, len(word))
}
```

Both programs:

```bash
go run ./cmd/topwords
```

Output:

    the   4
    cat   2
    on    2

```bash
go run ./cmd/longest
```

Output:

    Longest word: quick (5 letters)

`cat`, `on` and `sat` all appear twice. `Top` sorts equal counts A to Z, so `sat` is the
one left out.

**Common mistakes.**

- Keeping the lower case names in the new package. `main` then stops with
  `undefined: words.countWords`, because a lower case name is private to its package.
- Naming a variable `words` in `main`, as in `words := words.Top(counts, 3)`. The
  variable hides the package for the rest of the function, and the next `words.` call
  fails. Pick another name, such as `word` or `top`.
- Putting `longest.go`, with a second `func main`, next to `main.go` in `cmd/topwords`.
  Go stops with `main redeclared in this block`. Each program needs its own folder.
- Running `go run cmd/longest` without `./`. Go looks in the standard library, and the
  error contains `is not in std`.

## Problem 2 — Pass it in

**Problem.** Replace the package-level variables with a struct made by `New`, so that
each user of the package has its own count.

**How to think about it.** First, see the problem. Run `go test ./...` in the starter, and
one of its tests fails.

Output:

    --- FAIL: TestSecondVisit (0.00s)
        web_test.go:45: got "Hi! You are visitor number 3.\n", want "Hi! You are visitor number 2.\n"

`TestFirstVisit` already counted one visit, and the count is one variable for the whole
program, so the second test starts at 1, not 0. Each test would have to reset it, and
remember to.

The fix follows the notes server. Every package-level variable becomes a field of `App`.
`Setup` becomes `New`, which returns a new `App`. Every function that used the variables
becomes a method with the receiver `a *App`, and writes `a.visits` and `a.logger`. The
handler is registered as `a.handleHome`. The receiver must be a pointer: the `App` holds
a mutex, which must never be copied, and the count must change in the one real `App`.

**Worked solution.**

```go
// App holds what the handlers need. Make one with New.
type App struct {
	mu       sync.Mutex // protects visits
	visits   int
	logger   *slog.Logger
	greeting string
}

// New returns an App that logs to logger, and starts every reply with
// greeting.
func New(logger *slog.Logger, greeting string) *App {
	return &App{logger: logger, greeting: greeting}
}

// Handler returns the routes.
func (a *App) Handler() http.Handler {
	mux := http.NewServeMux()
	mux.HandleFunc("GET /{$}", a.handleHome)
	return mux
}

func (a *App) handleHome(w http.ResponseWriter, r *http.Request) {
	n := a.nextVisit()
	a.logger.Info("visit", "number", n)
	fmt.Fprintf(w, "%s You are visitor number %d.\n", a.greeting, n)
}

// nextVisit adds one to the count and returns it.
func (a *App) nextVisit() int {
	a.mu.Lock()
	defer a.mu.Unlock()

	a.visits++
	return a.visits
}
```

`visits` starts at 0 and the mutex starts unlocked, so `New` only fills in the other two.
In `main.go`, `web.Setup(logger, *greeting)` becomes `app := web.New(logger, *greeting)`,
and the server's `Handler` is `app.Handler()`. In the tests, each one makes its own:

```go
func TestTwoApps(t *testing.T) {
	first := New(quietLogger(), "A").Handler()
	second := New(quietLogger(), "B").Handler()

	visit(first)
	visit(first)
	got := visit(second)
	want := "B You are visitor number 1.\n"
	if got != want {
		t.Errorf("got %q, want %q", got, want)
	}
}
```

Now all three tests pass, in any order:

```bash
go test ./...
```

Output:

    ?   	visits/cmd/visits	[no test files]
    ok  	visits/internal/web	0.004s

**Common mistakes.**

- Writing the methods with a value receiver, `func (a App) nextVisit() int`. Each call
  works on a copy, so the count never gets past 1, and `go vet` reports that the call
  `passes lock by value`.
- Keeping `var visits int` at the top as well as the field. The methods may then use the
  wrong one without any error. Delete the old variables, and let Go find every place that
  still used them.
- Forgetting to change a test, so that it still calls `Setup`. Go stops with
  `undefined: Setup`, which is what you want: the compiler lists every place left to
  change.

## Done?

You can now lay out a program as a module with `cmd/` and `internal/`, give each package
one job, and pass in what it needs instead of using package-level variables. Chapter 48
continues in [48a. Interfaces and a thin main](48a-interfaces-and-a-thin-main.html),
which tests each part with fakes and keeps `main` thin.
