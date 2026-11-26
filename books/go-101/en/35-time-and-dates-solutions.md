# 35. Time and dates — Homework solutions

The solutions are in `exercises/35/homework/solutions/`. Run the first three from
`go-work`, as usual. The challenge is a module: go into its folder to run its tests.

    cd exercises/35/homework/solutions/04-due-label
    go test -v

## Problem 1 — Date formats

**Problem.** Print one time in five shapes, each with a layout.

**How to think about it.** Write each line you want, then swap every part for the same
part of the reference date, Monday, January 2, 2006, at 15:04:05. `2025` becomes `2006`,
`08` becomes `01`, `17` becomes `02`. For the day without a leading zero, use `2`. For
the names, `Monday` and `January`. For the 12-hour clock, `3` and `PM`. Everything else,
the `-`, `/`, `,` and spaces, stays as it is.

**Worked solution.**

```go
t := time.Date(2025, time.August, 17, 14, 5, 0, 0, time.UTC)

fmt.Println(t.Format("2006-01-02"))
fmt.Println(t.Format("02/01/2006"))
fmt.Println(t.Format("Monday, 2 January 2006"))
fmt.Println(t.Format("15:04"))
fmt.Println(t.Format("3:04 PM"))
```

Output:

    2025-08-17
    17/08/2025
    Sunday, 17 August 2025
    14:05
    2:05 PM

**Common mistakes.**

- `t.Format("YYYY-MM-DD")` or `t.Format("dd/mm/yyyy")`. Go prints the letters unchanged.
- `t.Format("2025-08-17")`. The layout must use the reference date, not your own. Go still
  finds pieces of the reference date in it: `2` is a day, `1` a month, `5` a second. It
  prints `17170-08-87`.
- `t.Format("01/02/2006")` for the second line. That is month first, `08/17/2025`, the
  American order. The layout's order is the order of the output.
- `03:04 PM` for the last line. That gives `02:05 PM`, with a zero. `3` has none.

## Problem 2 — Countdown

**Problem.** A duration flag, a check, and a countdown one second at a time.

**How to think about it.** `flag.Duration` from `08-timer.go` gives the flag. Check it
straight after `flag.Parse()`, before any work, and exit as Chapter 32 showed. The loop
counts a *duration* down: start at `*from`, take away `time.Second` each round, and stop
when nothing is left. A duration prints itself as `3s`, so the loop variable is also
what to print. Sleep one second after each line.

**Worked solution.**

```go
func main() {
	from := flag.Duration("from", 5*time.Second, "where to count down from, such as 10s")
	flag.Parse()

	if *from <= 0 {
		fmt.Fprintln(os.Stderr, "countdown: -from must be more than 0")
		os.Exit(1)
	}

	for left := *from; left > 0; left -= time.Second {
		fmt.Println(left)
		time.Sleep(time.Second)
	}
	fmt.Println("Go!")
}
```

Two runs:

    go run exercises/35/homework/solutions/02-countdown.go -from 3s
    3s
    2s
    1s
    Go!

    go run exercises/35/homework/solutions/02-countdown.go -from 0s
    countdown: -from must be more than 0
    exit status 1

`left -= time.Second` is `left = left - time.Second`, as with numbers. With `-from 2.5s`
it prints `2.5s`, `1.5s` and `500ms`: the countdown still works, just not on whole seconds.

**Common mistakes.**

- `time.Sleep(1)`. A bare `1` is one *nanosecond*, so the countdown flashes past at once.
  Always multiply by a unit: `time.Sleep(time.Second)`.
- Counting with an `int`, as `for i := 3; i > 0; i--`, and then
  `time.Sleep(i * time.Second)`. Go stops with `mismatched types int and time.Duration`.
  It would also sleep 3, 2 and 1 seconds, six in all.
- Writing `left >= 0` in the loop. That prints an extra `0s` before `Go!`.

## Problem 3 — Days between

**Problem.** Parse two dates from the command line and print the days between them.

**How to think about it.** Break it into steps: check the number of arguments, parse each
date, put them in order, subtract, print. Parsing happens twice, with the same friendly
message, so it gets a small function of its own that wraps `time.Parse`. Putting them in
order is one `if` with `Before` and a swap. `time.Parse` gives midnight UTC, so every day
is exactly 24 hours, and `Sub(...).Hours() / 24` is a whole number.

**Worked solution.**

```go
const layout = "2006-01-02"

// parseDate turns text into a date, with an error message for a person.
func parseDate(text string) (time.Time, error) {
	date, err := time.Parse(layout, text)
	if err != nil {
		return time.Time{}, fmt.Errorf("%q is not a date like 2025-08-17", text)
	}
	return date, nil
}

func main() {
	if len(os.Args) != 3 {
		fmt.Fprintln(os.Stderr, "usage: days-between FIRST-DATE SECOND-DATE")
		os.Exit(1)
	}

	first, err := parseDate(os.Args[1])
	if err != nil {
		fmt.Fprintln(os.Stderr, "days-between:", err)
		os.Exit(1)
	}
	second, err := parseDate(os.Args[2])
	if err != nil {
		fmt.Fprintln(os.Stderr, "days-between:", err)
		os.Exit(1)
	}

	if second.Before(first) {
		first, second = second, first
	}

	days := int(second.Sub(first).Hours() / 24)
	fmt.Printf("From %s %s to %s %s: %d days\n",
		first.Weekday(), first.Format(layout),
		second.Weekday(), second.Format(layout), days)
}
```

Some runs:

    go run exercises/35/homework/solutions/03-days-between.go 2025-08-17 2025-12-25
    From Sunday 2025-08-17 to Thursday 2025-12-25: 130 days

    go run exercises/35/homework/solutions/03-days-between.go 2025-12-25 2025-08-17
    From Sunday 2025-08-17 to Thursday 2025-12-25: 130 days

    go run exercises/35/homework/solutions/03-days-between.go 2025-08-17 25-12-2025
    days-between: "25-12-2025" is not a date like 2025-08-17
    exit status 1

`time.Time{}` is the zero value of a time, returned next to the error because something
must be. `first, second = second, first` swaps the two in one line: Go works out both
values on the right before it changes either variable.

**Common mistakes.**

- Printing the error from `time.Parse` as it is. `parsing time "25-12-2025" as
  "2006-01-02": cannot parse ...` is correct, but a user does not know what a layout is.
- Comparing with `second < first`. `<` only works on numbers and strings, and Go stops
  with `invalid operation: second < first (operator < not defined on struct)`. Use
  `Before`.
- Forgetting the swap. Reversed dates give a negative duration, and `-130 days`.

## Challenge — Due label

**Problem.** Describe a due date in words, counting calendar days.

**How to think about it.** Run the tests first. Both rows fail, because the starter
returns `"TODO"`:

    --- FAIL: TestLabel (0.00s)
        --- FAIL: TestLabel/tomorrow (0.00s)
            due_test.go:34: Label(Aug 18 09:00) = "TODO", want "due tomorrow"
        --- FAIL: TestLabel/in_five_days (0.00s)
            due_test.go:34: Label(Aug 22 12:00) = "TODO", want "due in 5 days"

The work is in two parts. First, a number: how many calendar days from `now` to `due`.
The chapter's last warning gives the method: copy each time to midnight UTC on its own
date, subtract, and divide the hours by 24. That copy is useful twice, so it gets a small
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

You can now read the clock, write and read dates, count days, wait, measure, and test
code that depends on the time. That is everything the Part 7 mini-project needs: on to
the [To-do Tool](project-06-todo-cli.html), a command-line tool with subcommands, a file,
dates, and tests.
