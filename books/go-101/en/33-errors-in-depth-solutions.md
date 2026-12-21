# 33. Errors in depth — Homework solutions

The `.go` solution files are in `exercises/33/homework/solutions/`. Run each one from
your `Go` folder, as usual.

## Problem 1 — Errors that say where

**Problem.** Add up a file of numbers, and make a bad line report its file and line
number without losing the original error.

**How to think about it.** The reading loop is `printNumbered` from Chapter 31, with a
total instead of printing. The line counter goes up at the top of every round, so it
is right even when the round fails. The file name is the parameter, and the line
number is the counter: both are things `sumFile` knows and `strconv.Atoi` does not,
which is exactly what to add. Use `%w`, because `main` looks inside the error.

**Worked solution.**

```go
func sumFile(name string) (int, error) {
	f, err := os.Open(name)
	if err != nil {
		return 0, err
	}
	defer f.Close()

	total := 0
	number := 0
	scanner := bufio.NewScanner(f)
	for scanner.Scan() {
		number++
		n, err := strconv.Atoi(strings.TrimSpace(scanner.Text()))
		if err != nil {
			return 0, fmt.Errorf("%s:%d: %w", name, number, err)
		}
		total += n
	}
	return total, scanner.Err()
}
```

Output:

    exercises/33/homework/numbers.txt: total 108
    Error: exercises/33/homework/bad-numbers.txt:3: strconv.Atoi: parsing "thirty": invalid syntax
    (a line is not a whole number)

The error from `os.Open` is returned as it is, because it already names the file.

**Common mistakes.**

- Writing `%v` instead of `%w`. The message is the same, but the last line of the
  output is missing: `errors.Is` can no longer find `strconv.ErrSyntax`.
- Counting lines only after a successful `Atoi`. The bad line is then reported as
  line 2, one too few, because the counter missed the line that failed.
- Adding the file name to the error from `os.Open` too. It prints the name twice:
  `nothing.txt: open nothing.txt: ...`.

## Problem 2 — Sentinel errors

**Problem.** Give `borrow` two kinds of failure that `main` can tell apart.

**How to think about it.** Each kind of failure is one sentinel, declared once at the
top with `errors.New`. The map lookup with `, ok` from Chapter 23 tells a missing
title apart from a book that is out: `ok` says whether the title is there, and the
value says whether it is out. Only the missing title needs the extra detail, so only
that one is wrapped. In `main`, a `switch` with `errors.Is` picks a reply, and the
`err != nil` case catches anything else.

**Worked solution.**

```go
var errNoSuchBook = errors.New("no such book")
var errAlreadyOut = errors.New("book is already out")

func borrow(library map[string]bool, title string) error {
	out, ok := library[title]
	if !ok {
		return fmt.Errorf("%w: %s", errNoSuchBook, title)
	}
	if out {
		return errAlreadyOut
	}
	library[title] = true
	return nil
}

func main() {
	library := map[string]bool{"Dune": false, "Emma": false, "Ulysses": true}

	for _, title := range []string{"Dune", "Dune", "Hamlet", "Ulysses"} {
		err := borrow(library, title)
		switch {
		case errors.Is(err, errNoSuchBook):
			fmt.Println("We do not have that one:", err)
		case errors.Is(err, errAlreadyOut):
			fmt.Printf("Sorry, %s is out. Try again next week.\n", title)
		case err != nil:
			fmt.Println("Error:", err)
		default:
			fmt.Printf("You borrowed %s.\n", title)
		}
	}
}
```

Output:

    You borrowed Dune.
    Sorry, Dune is out. Try again next week.
    We do not have that one: no such book: Hamlet
    Sorry, Ulysses is out. Try again next week.

The second `Dune` fails because the first call changed the map. A map is shared, not
copied, when passed to a function, as Chapter 23 showed.

**Common mistakes.**

- Checking with `err == errNoSuchBook`. It is `false` for `Hamlet`, because the
  error that came back is the wrapper, not the sentinel. Use `errors.Is`.
- Making the sentinel inside `borrow`, with `return errors.New("no such book")`. Each
  call then makes a new, different error, and `errors.Is` never matches. A sentinel is
  made once, outside any function.
- Using `library[title]` without `, ok`. A missing title gives `false`, the same as a
  book on the shelf, so `Hamlet` is "borrowed" and added to the map.

## Done?

Your errors now say what went wrong and where, and keep the original inside, so a
caller can still ask `errors.Is`. [Chapter 33a](33a-error-types.html) gives errors
details a program can read, and brings them to `main` as one message and an exit code.
