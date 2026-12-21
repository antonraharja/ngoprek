# 35a. Waiting, measuring and testing the clock

Chapter 35 worked with dates and amounts of time: making them, writing and reading them,
and doing math with them. This page uses the clock while the program runs. It waits for
a duration, measures how long some work takes, and shows how to test code that depends on
the time of day.

## Waiting

`time.Sleep` pauses the program for a duration. The `flag` package from Chapter 32 has a
flag for durations, so the user can type `2s` or `1m30s`. This is
`exercises/35/08-timer.go`, inside `main`:

```go
wait := flag.Duration("wait", 3*time.Second, "how long to wait, such as 90s or 2m")
flag.Parse()

fmt.Printf("Waiting %v...\n", *wait)
time.Sleep(*wait)
fmt.Println("Time is up!")
```

```bash
go run exercises/35/08-timer.go -wait 2s
```

Output:

    Waiting 2s...
    Time is up!

The second line comes two seconds after the first. `flag.Duration` reads the value with
`time.ParseDuration`, so `-wait "2 seconds"` is refused with the same kind of help as
`-times abc` was in Chapter 32.

::: try-this
Run `exercises/35/08-timer.go` with `-wait 1500ms`, then with `-wait 1m` and press
Ctrl+C before the minute is up. How does the program print 1500 milliseconds? Then
run it with `-wait "2 seconds"` and read the help it prints.
:::

## Measuring

To find out how long some work takes, note the time before, and ask how much has passed
after. This is `exercises/35/09-measure.go`. `isPrime` tries every divisor up to the square
root of the number, one at a time, so the work takes long enough to measure. `main` counts the primes below two million:

```go
start := time.Now()

count := 0
for n := range 2_000_000 {
	if isPrime(n) {
		count++
	}
}

elapsed := time.Since(start)
fmt.Println("Primes below 2,000,000:", count)
fmt.Println("That took", elapsed)
fmt.Println("Rounded: ", elapsed.Round(time.Millisecond))
```

One run on one computer.

Output:

    Primes below 2,000,000: 148933
    That took 287.4519ms
    Rounded:  287ms

The count is always the same. The time is different on every run, and on every computer.

- `time.Since(start)` is short for `time.Now().Sub(start)`: the duration since `start`.
  This is where the `m=` reading from Chapter 35 is used. It is a clock that only ever moves forward, so
  the measurement stays right even if the computer's clock is changed in the middle.
- `Round` rounds a duration to the nearest whole unit you give it, which is easier to
  read.
- `2_000_000` is two million. Go lets you put `_` between digits to make long numbers
  readable. It changes nothing else.

::: try-this
In `exercises/35/09-measure.go`, count the primes below one million instead, and run it a
few times. Does the time halve? Then round to `100*time.Millisecond` and compare the
`Rounded:` lines of several runs.
:::

## Testing code that uses the clock

A function that calls `time.Now()` itself is hard to test: its answer changes with the
time of day, so a test that passes in the morning fails in the evening. The fix is the
habit from Chapter 34a: **take the time as a parameter**. The program passes in
`time.Now()`, and the test passes in any time it likes.

This is `exercises/35/10-greeting/`, a module with a package `greeting`. In
`greeting/greeting.go`:

```go
// For returns a greeting that suits the time now. It takes the time as a
// parameter, so that a test can pass in any time it likes.
func For(now time.Time) string {
	hour := now.Hour()
	switch {
	case hour < 5:
		return "Good night"
	case hour < 12:
		return "Good morning"
	case hour < 18:
		return "Good afternoon"
	default:
		return "Good evening"
	}
}
```

`main.go` is one line of work:

```go
func main() {
	fmt.Println(greeting.For(time.Now()))
}
```

And `greeting/greeting_test.go` makes fixed times with `time.Date`, one per row, on both
sides of every edge:

```go
	tests := []struct {
		hour int
		want string
	}{
		{0, "Good night"},
		{4, "Good night"},
		{5, "Good morning"},
		{11, "Good morning"},
		{12, "Good afternoon"},
		{17, "Good afternoon"},
		{18, "Good evening"},
		{23, "Good evening"},
	}

	for _, tc := range tests {
		now := time.Date(2025, time.August, 17, tc.hour, 30, 0, 0, time.UTC)
		got := For(now)
		if got != tc.want {
			t.Errorf("For(%s) = %q, want %q", now.Format("15:04"), got, tc.want)
		}
	}
```

The rows have no names, so this test uses no `t.Run`. The message shows the time with
`Format`, which is easier to read than the whole time value.

Run the program and the tests from the module's folder. The tests are in a subfolder, so
use `./...`, as Chapter 34a mentioned:

```bash
cd exercises/35/10-greeting
go run .
go test ./...
```

`go run .` prints a greeting for the time you run it, such as `Good afternoon`. `go test`
prints one line per package.

Output:

    ?   	greetingapp	[no test files]
    ok  	greetingapp/greeting	0.177s

`?` means the `main` package has no tests, which is fine: it only passes the time in. The
tests pass at any time of day, which is the whole point. Go back with `cd ../../..`.

The to-do list in the mini-project works the same way. Its `tasks` package never calls
`time.Now()`. `main.go` does, and passes the time in.

::: try-this
In `exercises/35/10-greeting/greeting/greeting.go`, change `hour < 12` to `hour <= 12`,
and run `go test ./...` in the module's folder. Which row fails, and what does its message
say? Put the line back afterwards.
:::

## Homework

Homework starters are in `exercises/35/homework/`. The two problems are single files that
run from your `Go` folder, as usual. The challenge is a module with tests: `cd` into its
folder.

::: homework
### Problem 1 — Countdown

Open `exercises/35/homework/02-countdown.go`. Add a flag `-from`, a duration with a default
of 5 seconds. Count down from it, one line per second, then print `Go!`. For `-from 3s`,
it prints `3s`, `2s`, `1s` and `Go!`. If `-from` is 0 or less, print an error to standard
error and exit with code 2, as for a bad flag value in Chapter 32.

### Problem 2 — Typing timer

Open `exercises/35/homework/05-typing-timer.go`. Show the sentence in `sentence` and ask
the user to type it and press Enter. Measure how long the typing takes, then print three
lines: `Time:` with the time rounded to a tenth of a second, `Speed:` with the characters
per second to one decimal place, and `Perfect!` if the typed text is the same as the
sentence, or `Not quite the same.` if it is not. A duration has a `Seconds` method, like
`Minutes` and `Hours`. A run where the typing took a little over 8 seconds:

Input:

```text
The quick brown fox jumps over the lazy dog
```

Output:

    Type this sentence and press Enter:
    The quick brown fox jumps over the lazy dog
    The quick brown fox jumps over the lazy dog
    Time: 8.3s
    Speed: 5.2 characters per second
    Perfect!

### Challenge — Due label

Folder: `exercises/35/homework/04-due-label/`. Write `Label(due, now)` in `due.go`, which
describes a due date as seen from `now`: `due today`, `due tomorrow`, `due in 5 days`,
`overdue by 1 day` or `overdue by 3 days`. It counts calendar days, so the time of day
does not matter. Two rows in `due_test.go` fail until it works. Then add rows for "due
today", "overdue by 1 day", "overdue by 3 days", and a due date at 01:00 when `now` is
23:00 the night before. The table uses one `now` for every row, so write that last case
as a test function of its own.
:::

Stuck or done? Open the [homework solutions page](35a-waiting-measuring-testing-solutions.html).

That is the end of Chapter 35. Next is the [Mini-project: To-do Tool](project-06-todo-cli.html).
