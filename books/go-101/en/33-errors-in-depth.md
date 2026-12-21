# 33. Errors in depth

You have been handling errors since Chapter 21a. A function returns an `error` as its
last value, the caller checks `if err != nil` on the next line, and `errors.New` or
`fmt.Errorf` makes a new one. Chapter 29a showed that `error` is an interface, so your
own types can be errors. Chapter 31 used `errors.Is(err, os.ErrNotExist)` without
explaining it, and Chapter 32 sent messages to standard error and ended with an exit
code.

That is enough for small programs. In a tool that reads files, a few questions come
up again and again:

- The error says `invalid syntax`. In which file, on which line?
- How do you add those details without losing the original error?
- How does the caller find out what *kind* of error it got, to decide what to do?
- Which function should print the error, and which should only pass it on?

This chapter answers the first two with wrapping, and starts on the third with
sentinel errors. Chapter 33a finishes the third with error types of your own, answers
the fourth, and ends with the tidy way to turn an error into a message and an exit code
that Chapter 32 promised.

## An error should say what and where

Here is a small scores file, `exercises/33/bad-scores.txt`. Each line has a name and
a number of points, and line 3 has a mistake:

    Keiko 12
    Arif 9
    Budi ten
    Sari 15

`exercises/33/01-add-context.go` adds up the points twice. `totalBare` passes the
error from `strconv.Atoi` straight back, as you have done so far:

```go
points, err := strconv.Atoi(fields[1])
if err != nil {
	return 0, err
}
```

`totalWithContext` counts the lines, and puts the file name and the line number in
front of the error:

```go
points, err := strconv.Atoi(fields[1])
if err != nil {
	return 0, fmt.Errorf("%s:%d: %w", name, number, err)
}
```

`main` runs both on the bad file.

Output:

    Bare:         strconv.Atoi: parsing "ten": invalid syntax
    With context: exercises/33/bad-scores.txt:3: strconv.Atoi: parsing "ten": invalid syntax

The first message is true, but useless in a file of a thousand lines. The second says
exactly where to look. `name:line:` in front is the form the Go compiler uses for its
own errors, as Chapter 10 showed, and many tools copy it.

`%w` is a verb that only `fmt.Errorf` has. In the message it prints the error like
`%v` would. What else it does is the next section.

`strconv.Atoi` itself already follows the rule: it says what it was doing (`parsing`)
and with which text (`"ten"`). Go programmers write error messages in a certain way,
because messages get joined together like this one:

- Say what was being done, and with which value: `parsing "ten"`, `open notes.txt`.
- Add only what the error does not say yet. The error from `os.Open` already holds the
  file name, so `fmt.Errorf("open %s: %w", name, err)` would print the name twice.
- Start with a small letter and leave out the full stop at the end. The message is
  often the middle of a longer one, and `reading settings: Open failed.: ...` reads
  badly.

::: note
Both functions read `fields[1]` without checking that the line has two fields. A line
with only a name would stop the program with `index out of range`. The full parser
in Chapter 33a checks.
:::

## Wrapping: an error inside an error

`fmt.Errorf` with `%v` makes a new error out of the old one's *text*. With `%w` it
**wraps** the old error: the new error holds the old one inside it, like a letter in
an envelope with a note written on the outside. The text looks the same, but the
original is still there for anyone who wants to look. This is
`exercises/33/02-wrap.go`:

```go
func readWithW(name string) error {
	_, err := os.ReadFile(name)
	if err != nil {
		return fmt.Errorf("reading settings: %w", err)
	}
	return nil
}
```

`readWithV` is the same with `%v`. `main` calls both on a file that does not exist:

```go
errW := readWithW("no-such-file.txt")
errV := readWithV("no-such-file.txt")

fmt.Println(errW)
fmt.Println(errV)

fmt.Printf("readWithW still holds ErrNotExist: %v\n", errors.Is(errW, os.ErrNotExist))
fmt.Printf("readWithV still holds ErrNotExist: %v\n", errors.Is(errV, os.ErrNotExist))

fmt.Println("Unwrapped once:", errors.Unwrap(errW))
```

On Windows it prints this.

Output:

    reading settings: open no-such-file.txt: The system cannot find the file specified.
    reading settings: open no-such-file.txt: The system cannot find the file specified.
    readWithW still holds ErrNotExist: true
    readWithV still holds ErrNotExist: false
    Unwrapped once: open no-such-file.txt: The system cannot find the file specified.

On Ubuntu, `The system cannot find the file specified.` reads
`no such file or directory` instead. The same goes for the other outputs in this
chapter and in Chapter 33a.

The two messages are the same, but only the wrapped error still knows that the file
does not exist. The `%v` version is just text now: a caller that wants to treat a
missing file as "use the defaults", as in Chapter 31, can no longer tell.

`errors.Unwrap` takes off one envelope and gives back the error inside, or `nil` if
there is none. You will rarely call it yourself, but it shows what `errors.Is` does:
it compares the error with the target, and if they are not the same, unwraps and
compares again, all the way down.

This is the explanation Chapter 31 promised. Even without your wrapping, the error
from `os.ReadFile` is already an envelope. Its type is `*fs.PathError`, from the
`io/fs` package, and it holds three things: the operation (`open`), the path
(`no-such-file.txt`), and the error from the operating system. That last one is not
`os.ErrNotExist` itself, but `errors.Is` recognises it as meaning "does not exist". So `err == os.ErrNotExist` is `false`, because the outside
envelope is a `PathError`, while `errors.Is` opens it and finds the match inside.

::: warn
Always compare errors with `errors.Is`, not `==`. `==` only looks at the outside
envelope, so it stops working as soon as someone, perhaps you, adds a wrap.
:::

Use `%w` when you add context to an error you pass on. Use `%v` only when you want to
hide the original on purpose, so that callers do not depend on it.

## Sentinel errors

`os.ErrNotExist` is a **sentinel error**: one error value, made once, that stands for
one kind of problem. Callers check for it with `errors.Is`. You already know another
from Chapter 21a without its name: when `ReadString` runs out of input, the error it
returns is `io.EOF` ("end of file").

Your own sentinel errors are package-level variables made with `errors.New`. This is
`exercises/33/03-sentinel.go`:

```go
var errNoName = errors.New("no name given")
var errNotFound = errors.New("no such player")

// findScore returns the score of the named player.
func findScore(scores map[string]int, name string) (int, error) {
	if name == "" {
		return 0, errNoName
	}
	score, ok := scores[name]
	if !ok {
		return 0, fmt.Errorf("%w: %s", errNotFound, name)
	}
	return score, nil
}
```

`errNoName` is returned as it is. `errNotFound` is wrapped, so that the message also
says *which* name was missing. The `%w` can be anywhere in the format, here at the
start. `main` asks each player and picks a reply with a `switch` from Chapter 16:

```go
for _, name := range []string{"Keiko", "Budi", ""} {
	score, err := findScore(scores, name)
	switch {
	case errors.Is(err, errNotFound):
		fmt.Println("Not on the board:", err)
	case errors.Is(err, errNoName):
		fmt.Println("Type a name first.")
	case err != nil:
		fmt.Println("Error:", err)
	default:
		fmt.Printf("%s has %d points.\n", name, score)
	}
}
```

Output:

    Keiko has 12 points.
    Not on the board: no such player: Budi
    Type a name first.

`errors.Is(nil, errNotFound)` is `false`, so a `nil` error falls through to `default`.
The `case err != nil` line catches any other error, in case `findScore` one day
returns a new kind. Without it, that error would be treated as success.

Sentinel names start with `err`, or with `Err` when another package should see them,
as Chapter 25 explained for all names: `os.ErrNotExist`, `io.EOF`. The caller decides
with `errors.Is`, never by reading the message. Messages are for people, and you
should be free to change one without breaking a program that checks for it.

::: try-this
In `exercises/33/03-sentinel.go`, add a sentinel `errBanned` and a check in
`findScore` that returns it for the name `"Cheater"`. Give it its own `case` in
`main`.
:::

## Homework

Homework starters are in `exercises/33/homework/`, with the files they read. Each
starter runs as it is, with a placeholder.

::: homework
### Problem 1 — Errors that say where

Open `exercises/33/homework/01-sum-file.go`. Write `sumFile`, which adds up a file
with one whole number per line. When a line is not a number, wrap the error from
`strconv.Atoi` with the file name and the line number, using `%w`. `main` is finished.
It checks for `strconv.ErrSyntax`, a sentinel that `strconv` wraps inside its own
errors, and that check only works if your wrap keeps the original.

### Problem 2 — Sentinel errors

Open `exercises/33/homework/02-library.go`. Declare two sentinel errors,
`errNoSuchBook` and `errAlreadyOut`, and write `borrow`, which returns them. Wrap
`errNoSuchBook` with the title. In `main`, use `errors.Is` to print a friendly line
for each.
:::

Stuck or done? Open the [homework solutions page](33-errors-in-depth-solutions.html).

The chapter continues in [33a. Error types and exit codes](33a-error-types.html).
