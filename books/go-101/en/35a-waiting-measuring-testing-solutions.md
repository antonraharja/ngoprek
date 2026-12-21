# 35a. Waiting, measuring and testing the clock — Homework solutions

The solutions are in `exercises/35/homework/solutions/`. Run the two problems from your
`Go` folder, as usual. The challenge is a module: go into its folder to run its tests.

```bash
cd exercises/35/homework/solutions/04-due-label
go test -v
```

## Problem 1 — Countdown

**Problem.** A duration flag, a check, and a countdown one second at a time.

**How to think about it.** `flag.Duration` from `08-timer.go` gives the flag. Check it
straight after `flag.Parse()`, before any work, and exit with code 2, as Chapter 32 did
for a bad flag value. The loop counts a *duration* down: start at `*from`, take away
`time.Second` each round, and stop when nothing is left. A duration prints itself as `3s`, so the loop variable is also
what to print. Sleep one second after each line.

**Worked solution.**

```go
func main() {
	from := flag.Duration("from", 5*time.Second, "where to count down from, such as 10s")
	flag.Parse()

	if *from <= 0 {
		fmt.Fprintln(os.Stderr, "countdown: -from must be more than 0")
		os.Exit(2)
	}

	for left := *from; left > 0; left -= time.Second {
		fmt.Println(left)
		time.Sleep(time.Second)
	}
	fmt.Println("Go!")
}
```

Two runs:

```bash
go run exercises/35/homework/solutions/02-countdown.go -from 3s
```

Output:

    3s
    2s
    1s
    Go!

```bash
go run exercises/35/homework/solutions/02-countdown.go -from 0s
```

Output:

    countdown: -from must be more than 0
    exit status 2

`left -= time.Second` is `left = left - time.Second`, as with numbers. With `-from 2.5s`
it prints `2.5s`, `1.5s` and `500ms`: the countdown still works, just not on whole seconds.

**Common mistakes.**

- `time.Sleep(1)`. A bare `1` is one *nanosecond*, so the countdown flashes past at once.
  Always multiply by a unit: `time.Sleep(time.Second)`.
- Counting with an `int`, as `for i := 3; i > 0; i--`, and then
  `time.Sleep(i * time.Second)`. Go stops with `mismatched types int and time.Duration`.
  It would also sleep 3, 2 and 1 seconds, six in all.
- Writing `left >= 0` in the loop. That prints an extra `0s` before `Go!`.

## Problem 2 — Typing timer

**Problem.** Time how long the user takes to type a sentence, and work out the speed.

**How to think about it.** This is the stopwatch from `09-measure.go` around one
`ReadString` from Chapter 15. Call `time.Now()` straight after printing the sentence, and
`time.Since` straight after `ReadString` returns, so that only the typing is measured. A
tenth of a second is 100 milliseconds, so round with `Round(100*time.Millisecond)`. For the
speed, `elapsed.Seconds()` gives the time as a `float64`, but `len(sentence)` is an `int`:
turn it into a `float64` before dividing, as in Chapter 13. `ReadString` keeps the Enter
at the end of the text, so trim it before you compare. If the input ends with nothing
typed, the error check from Chapter 21a stops the program before it divides.

**Worked solution.**

```go
const sentence = "The quick brown fox jumps over the lazy dog"

func main() {
	reader := bufio.NewReader(os.Stdin)

	fmt.Println("Type this sentence and press Enter:")
	fmt.Println(sentence)

	start := time.Now()
	text, err := reader.ReadString('\n')
	elapsed := time.Since(start)

	typed := strings.TrimSpace(text)
	if err != nil && typed == "" {
		fmt.Println("Nothing was typed.")
		return
	}
	speed := float64(len(sentence)) / elapsed.Seconds()

	fmt.Println("Time:", elapsed.Round(100*time.Millisecond))
	fmt.Printf("Speed: %.1f characters per second\n", speed)
	if typed == sentence {
		fmt.Println("Perfect!")
	} else {
		fmt.Println("Not quite the same.")
	}
}
```

```bash
go run exercises/35/homework/solutions/05-typing-timer.go
```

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

The time is different on every run. The sentence has 43 characters, and 43 divided by 8.3
seconds is about 5.2. A time that rounds to exactly 9 seconds prints as `9s`, not `9.0s`: a
duration prints only the parts it has.

**Common mistakes.**

- `len(sentence) / elapsed.Seconds()`. Go stops with `invalid operation: len(sentence) /
  elapsed.Seconds() (mismatched types int and float64)`. Write `float64(len(sentence))`.
- Comparing `text == sentence` without `strings.TrimSpace`. `text` ends with the Enter, so
  the answer is always `Not quite the same.`
- Calling `time.Now()` before printing the sentence. The printing is so fast that it changes
  little here, but in general start the clock right before the thing you want to measure.

## Challenge — Due label

**Problem.** Describe a due date in words, counting calendar days.

**How to think about it.** Run the tests first. Both rows fail, because the starter
returns `"TODO"`.

Output:

    --- FAIL: TestLabel (0.00s)
        --- FAIL: TestLabel/tomorrow (0.00s)
            due_test.go:36: Label(Aug 18 09:00) = "TODO", want "due tomorrow"
        --- FAIL: TestLabel/in_five_days (0.00s)
            due_test.go:36: Label(Aug 22 12:00) = "TODO", want "due in 5 days"

The work is in two parts. First, a number: how many calendar days from `now` to `due`.
The end of "Date math" in Chapter 35 gives the method: copy each time to midnight UTC on
its own date, subtract, and divide the hours by 24. That copy is useful twice, so it gets a small
helper, `calendarDay`. Second, turn the number into words: a `switch` with one case per
label. The number is negative for overdue dates, so `-days` gives the positive count.

Then add the rows. Each new row tests something the first two do not: the same day at a
later and an earlier hour, one day and several days overdue, a date in the next month,
and the late-night case in a test of its own, since it needs a different `now`.

**Worked solution.** `due.go`:

```go
// calendarDay keeps only the year, month and day of t, at midnight UTC. A day
// in UTC is always exactly 24 hours long.
func calendarDay(t time.Time) time.Time {
	return time.Date(t.Year(), t.Month(), t.Day(), 0, 0, 0, 0, time.UTC)
}

func Label(due time.Time, now time.Time) string {
	days := int(calendarDay(due).Sub(calendarDay(now)).Hours() / 24)

	switch {
	case days == 0:
		return "due today"
	case days == 1:
		return "due tomorrow"
	case days > 1:
		return fmt.Sprintf("due in %d days", days)
	case days == -1:
		return "overdue by 1 day"
	default:
		return fmt.Sprintf("overdue by %d days", -days)
	}
}
```

The new rows in `due_test.go`, and the late-night test:

```go
		{"today, later", day(17, 23), "due today"},
		{"today, earlier", day(17, 1), "due today"},
		{"yesterday", day(16, 12), "overdue by 1 day"},
		{"three days ago", day(14, 8), "overdue by 3 days"},
		{"next month", time.Date(2025, time.September, 1, 0, 0, 0, 0, time.UTC), "due in 15 days"},
```

```go
func TestLabelLateAtNight(t *testing.T) {
	now := day(17, 23)
	due := day(18, 1)

	got := Label(due, now)
	if got != "due tomorrow" {
		t.Errorf("two hours later, after midnight: got %q, want %q", got, "due tomorrow")
	}
}
```

`go test -v` now shows `TestLabel` with seven subtests, and `TestLabelLateAtNight`, all
passing. `"due in 15 days"` checks that counting works across the end of a month: August
has 31 days, so from August 17 to September 1 is 15.

The To-do Tool in the mini-project uses this same `calendarDay` to show how old each task
is.

**Common mistakes.**

- Subtracting the times as they are, without `calendarDay`. The late-night test fails with
  `due today`, since two hours divided by 24 is 0. Other rows where the clock times do not
  line up are one day off too: `"tomorrow"`, at 09:00 against 10:00, gives `due today`.
- Writing the `switch` cases in another order, with `days > 0` before `days == 1`. The
  first case that is true wins, so tomorrow would print `due in 1 days`.
- Writing `overdue by %d days` with `days`. That prints `overdue by -3 days`.

## Done?

You can now wait, measure, and test code that depends on the time. Together with Chapter
35, that is everything the Part 7 mini-project needs: on to the
[To-do Tool](project-06-todo-cli.html), a command-line tool with subcommands, a file, dates,
and tests.
