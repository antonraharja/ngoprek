# 35. Time and dates — Homework solutions

The solutions are in `exercises/35/homework/solutions/`. Run them from your `Go` folder,
as usual.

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

## Problem 2 — Days between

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
		os.Exit(2)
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

```bash
go run exercises/35/homework/solutions/03-days-between.go 2025-08-17 2025-12-25
```

Output:

    From Sunday 2025-08-17 to Thursday 2025-12-25: 130 days

```bash
go run exercises/35/homework/solutions/03-days-between.go 2025-12-25 2025-08-17
```

Output:

    From Sunday 2025-08-17 to Thursday 2025-12-25: 130 days

```bash
go run exercises/35/homework/solutions/03-days-between.go 2025-08-17 25-12-2025
```

Output:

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

## Done?

You can now read the clock, write and read dates, work with amounts of time, and count
days. The chapter continues in [35a. Waiting, measuring and testing the clock](35a-waiting-measuring-testing.html),
which uses the clock while the program runs.
