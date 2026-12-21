# 33a. Error types and exit codes

Chapter 33 added the file and the line to an error with `%w`, and used sentinel errors
to tell the caller *what kind* of problem it got. This page continues with errors
that carry details a program can use, with several problems reported at once, and
with the question of which function prints the error. It ends with a small tool that
turns any error into one message and an exit code.

The examples read the same files as Chapter 33: `exercises/33/scores.txt` and
`exercises/33/bad-scores.txt`.

## An error type of your own

A sentinel says *what kind* of problem it was, but carries no details a program can
use. The message `exercises/33/bad-scores.txt:3: ...` holds a file and a line, but
only as text. When the caller needs the details as values, make an error type, as
Chapter 29a did with `levelError`. This is `exercises/33/04-custom-type.go`:

```go
// parseError reports a line in a scores file that could not be read.
type parseError struct {
	file    string
	line    int
	problem string
}

func (e parseError) Error() string {
	return fmt.Sprintf("%s:%d: %s", e.file, e.line, e.problem)
}
```

`parseScores` reads the file into a slice of `score` structs. Every bad line returns
a `parseError`. The first check fixes the `index out of range` problem from the start
of Chapter 33:

```go
fields := strings.Fields(line)
if len(fields) != 2 {
	return nil, parseError{file: name, line: number, problem: "want a name and a score"}
}
points, err := strconv.Atoi(fields[1])
if err != nil {
	problem := fmt.Sprintf("score %q is not a whole number", fields[1])
	return nil, parseError{file: name, line: number, problem: problem}
}
scores = append(scores, score{name: fields[0], points: points})
```

The problem now says `score "ten" is not a whole number` instead of passing on
`strconv.Atoi: parsing "ten": invalid syntax`. That message is about Go functions,
while the person reading it cares about their file. When an error means "the input
is wrong", a message in the input's own words helps them fix it.

To get the details back, the caller uses **`errors.As`**:

```go
func report(name string) {
	scores, err := parseScores(name)
	if err != nil {
		fmt.Println("Error:", err)

		var pe parseError
		if errors.As(err, &pe) {
			fmt.Printf("Open %s and fix line %d.\n", pe.file, pe.line)
		}
		return
	}
	...
}
```

`main` calls `report` for a good file, the bad file, and a missing one. On Windows it
prints this.

Output:

    exercises/33/scores.txt: 3 players, 36 points
    Error: exercises/33/bad-scores.txt:3: score "ten" is not a whole number
    Open exercises/33/bad-scores.txt and fix line 3.
    Error: open exercises/33/no-such-file.txt: The system cannot find the file specified.

On Ubuntu the last line ends in `no such file or directory`.

`errors.As` is to the type assertion of Chapter 29a what `errors.Is` is to `==`. It
looks through every layer of wrapping for an error of the type of `pe`. If it finds
one, it copies it into `pe` and returns `true`. That is why it takes `&pe`, a
pointer: as Chapter 27 showed, a function needs a pointer to fill in your variable.
For the missing file, no layer is a `parseError`, so it returns `false`, and only the
`Error:` line prints.

The type of the variable must match the type that was returned exactly.
`parseScores` returns `parseError` values, so `pe` is a `parseError`. Many error
types in the standard library are returned as pointers, such as `*fs.PathError`, and
then the variable must be a pointer too: `var pathErr *fs.PathError`.

::: try-this
In the `report` function of `exercises/33/04-custom-type.go`, add a second check
with `var pathErr *fs.PathError` and `errors.As(err, &pathErr)`, and print
`pathErr.Path`. Add `"io/fs"` to the imports. Which of the three files reaches it?
:::

::: note
When your error type holds another error, for example the one from `strconv.Atoi`,
give it a method `Unwrap() error` that returns that error. `errors.Is` and
`errors.As` then look inside your type too, as they do for `*fs.PathError`.
:::

Which to use? Start with `fmt.Errorf` and `%w`. Add a sentinel when a caller needs to
react to one kind of problem. Make an error type when a caller needs the details as
values.

## Several problems at once

A function that stops at the first problem makes the user fix one thing, run again,
find the next, and run again. When checking a form or a whole file, it is kinder to
report everything at once. `errors.Join` combines several errors into one. This is
`exercises/33/05-join.go`:

```go
var errTooLong = errors.New("name is too long")

// checkPlayer returns every problem with a new player, or nil if there are none.
func checkPlayer(name string, points int) error {
	var problems []error
	if name == "" {
		problems = append(problems, errors.New("name is empty"))
	}
	if len(name) > 10 {
		problems = append(problems, fmt.Errorf("%w: %q has %d letters, the most is 10", errTooLong, name, len(name)))
	}
	if points < 0 {
		problems = append(problems, fmt.Errorf("points %d is below 0", points))
	}
	return errors.Join(problems...)
}
```

`problems...` spreads the slice into separate arguments, as with `append` in
Chapter 22. `main` checks a good player and a bad one:

```go
fmt.Println("Keiko, 12:", checkPlayer("Keiko", 12))

err := checkPlayer("Bartholomew", -5)
fmt.Println("Bartholomew, -5:")
fmt.Println(err)
fmt.Println("Too long?", errors.Is(err, errTooLong))
```

Output:

    Keiko, 12: <nil>
    Bartholomew, -5:
    name is too long: "Bartholomew" has 11 letters, the most is 10
    points -5 is below 0
    Too long? true

- With no problems, the slice is empty and `errors.Join` returns `nil`. So the
  function returns `nil` when all is well, as an error-returning function should.
- The joined error's message is the messages of its parts, one per line.
- `errors.Is` and `errors.As` look inside every part.

## Return, handle, or exit

Every time you write `if err != nil`, you choose one of three things.

| Where you are | What to do |
|---------------|------------|
| A function that cannot fix the problem | **Return** it, wrapped with what this function knows and the caller does not. |
| A function that knows what the problem means | **Handle** it: use a default, skip the line, ask again, choose a reply. |
| `main` | **Exit**: print one clear message to standard error, and end with a code that is not `0`. |

Most functions are in the first row. `parseScores` cannot know whether a bad line
should stop the program or just be reported, so it returns the error with the file
and line added. `loadName` in Chapter 31 was in the second row: a missing file means
"use the defaults", and it says so. Only `main` knows that this is a command-line
tool, with a standard error and an exit code, so only `main` exits.

Two habits follow from the table:

- **Handle an error once.** A function that prints an error *and* returns it makes
  the message appear twice, once here and once wherever the caller prints it. Either
  deal with it, or pass it on.

  ```go
  if err != nil {
  	fmt.Println("Error:", err) // printed here...
  	return err                 // ...and again by the caller
  }
  ```

- **Do not throw errors away.** `_` in place of `err` hides every problem. Use it only
  when you are sure the error cannot matter, and say why in a comment.

::: note
You have seen Go stop a program with `panic`, for an index out of range in Chapter 22
and a `nil` pointer in Chapter 27. A panic means a **bug**: the program did something
that should never happen. A missing file or a typo in the input is not a bug. It is
an ordinary error, and it is returned, not panicked.
:::

## A tool that exits cleanly

Chapter 32 warned that `os.Exit` skips deferred calls, and said to call it only in
`main`, after the work is done. The tidy way to arrange that is to move all the work
out of `main` into a function, usually called `run`, that returns an error. `main`
then does just one job: it turns that error into a message and an exit code. This is
`exercises/33/06-run.go`:

```go
var errUsage = errors.New("wrong usage")

func main() {
	err := run(os.Args[1:])
	if errors.Is(err, errUsage) {
		fmt.Fprintln(os.Stderr, "usage: scores FILE")
		os.Exit(2)
	}
	if err != nil {
		fmt.Fprintln(os.Stderr, "scores:", err)
		os.Exit(1)
	}
}

// run does the whole job, and returns an error instead of exiting.
func run(args []string) error {
	if len(args) != 1 {
		return errUsage
	}

	scores, err := parseScores(args[0])
	if err != nil {
		return err
	}

	total := 0
	for _, s := range scores {
		fmt.Printf("%-8s %3d\n", s.name, s.points)
		total += s.points
	}
	fmt.Printf("%-8s %3d\n", "Total", total)
	return nil
}
```

`parseScores` and `parseError` are the ones from `04-custom-type.go`. Look at what
this arrangement gives you:

- **Deferred calls always run.** By the time `main` calls `os.Exit`, `run` has
  returned, and so has every function it called. Every deferred `Close` has
  already happened.
- **One place decides the exit code.** A sentinel, `errUsage`, tells wrong usage
  (code 2) apart from a failure (code 1), with the table from Chapter 32.
- **`run` returns `err` as it is.** The error from `parseScores` already says the
  file and line, and the one from `os.Open` already says the file. Wrapping them again
  would add nothing.
- **`run` is easy to test.** It takes the arguments as a slice, so a test can call it
  with any arguments, without a terminal. Chapter 34 is about tests.

The smallest form of the pattern has only the second `if`: `main` calls `run`, prints
any error to standard error with the tool's name in front, and calls `os.Exit(1)`.
Add the check for wrong usage when the tool needs a second exit code. The To-do Tool
at the end of this part does, with a small error type and `errors.As` in place of the
sentinel, because each of its usage mistakes has its own message.

Three runs:

```bash
go run exercises/33/06-run.go exercises/33/scores.txt
```

Output:

    Keiko     12
    Arif       9
    Sari      15
    Total     36

```bash
go run exercises/33/06-run.go exercises/33/bad-scores.txt
```

Output:

    scores: exercises/33/bad-scores.txt:3: score "ten" is not a whole number
    exit status 1

```bash
go run exercises/33/06-run.go
```

Output:

    usage: scores FILE
    exit status 2

Build it, and the exit code is the program's own.

Windows:

```bash
go build -o scores.exe exercises/33/06-run.go
.\scores.exe nothing.txt
```

Output:

    scores: open nothing.txt: The system cannot find the file specified.

Ubuntu:

```bash
go build -o scores exercises/33/06-run.go
./scores nothing.txt
```

Output:

    scores: open nothing.txt: no such file or directory

Then ask for the exit code.

Windows:

```bash
$LASTEXITCODE
```

Ubuntu:

```bash
echo $?
```

Output:

    1

Every message starts with the tool's name, says what went wrong and where, and goes
to standard error. That is all a user needs to fix the problem.

::: try-this
Give `exercises/33/06-run.go` a second sentinel, `errNoScores`, that `run` returns
when the file has no scores in it. Make `main` print `scores: the file is empty` for
it and exit with code 1. Try it on an empty file.
:::

## Homework

Homework starters are in `exercises/33/homework/`, with the files they read. Each
starter runs as it is, with a placeholder.

::: homework
### Problem 1 — An error type of your own

Open `exercises/33/homework/03-settings.go`. Finish `loadSettings`, which reads
`key = value` lines. A missing file is not an error. A line with no `=` returns a
`lineError`. Write its `Error` method, and in `main`, use `errors.As` to print the
line number.

### Challenge — A score file checker

Open `exercises/33/homework/04-check-scores.go`. Write `check FILE...`, which checks
scores files and reports every bad line of every file, collected with `errors.Join`.
A file it cannot open is one more problem, not the end. Use the `run` pattern, and
exit with `0`, `1` or `2`. Try it on `exercises/33/homework/messy-scores.txt`.
:::

Stuck or done? Open the [homework solutions page](33a-error-types-solutions.html).

That is the end of Chapter 33. The next chapter is [Chapter 34 — Testing with go test](34-testing.html).
