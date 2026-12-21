# 35. Time and dates

A to-do list should remember when each task was added. A reminder needs to know how long
to wait. A report wants today's date at the top. All of these need the `time` package,
the last tool before the Part 7 mini-project.

This chapter shows how to get the current time, make dates of your own, turn them into
text and back, work with amounts of time, add to dates and count the days between them,
and find the day of the week.

## The time now

`time.Now()` returns the current date and time, as a value of the type `time.Time`. This
is `exercises/35/01-now.go`, inside `main`:

```go
now := time.Now()
fmt.Println(now)

fmt.Println("Year:   ", now.Year())
fmt.Println("Month:  ", now.Month())
fmt.Println("Day:    ", now.Day())
fmt.Println("Weekday:", now.Weekday())
fmt.Printf("Time:    %02d:%02d\n", now.Hour(), now.Minute())
```

The output depends on when you run it. On a Sunday afternoon in August 2025, in Jakarta,
it printed this.

Output:

    2025-08-17 14:05:09.4515339 +0700 +07 m=+0.000519801
    Year:    2025
    Month:   August
    Day:     17
    Weekday: Sunday
    Time:    14:05

The first line is the whole value: the date, the time down to a tiny part of a second,
and the **time zone**, here 7 hours ahead of UTC. The zone's name at the end depends on
your computer's settings. The `m=` part is something Go keeps for measuring time, shown
in Chapter 35a. You never need to read it.

A `time.Time` has a method for each part: `Year`, `Month`, `Day`, `Hour`, `Minute`,
`Second` and `Weekday`. `Year`, `Day`, `Hour` and `Minute` give an `int`. `Month` and
`Weekday` give their own types, `time.Month` and `time.Weekday`, which print as a name.
`%02d` is the `%5d` from Chapter 14 with a `0` in front: it pads the number to two
digits with zeros instead of spaces, so 9:05 prints as `09:05`.

## A date of your own

Most dates in a program are not "now": a birthday, a due date, the date in a file.
`time.Date` makes one from its parts. This is `exercises/35/02-date.go`, inside `main`:

```go
start := time.Date(2025, time.August, 17, 9, 30, 0, 0, time.UTC)
fmt.Println(start)
fmt.Println(start.Year(), start.Month(), start.Day())
fmt.Println(start.Weekday())

// Go moves values that are too big into the next month.
odd := time.Date(2025, time.January, 32, 0, 0, 0, 0, time.UTC)
fmt.Println(odd.Month(), odd.Day())

// time.Local is the time zone of your computer.
meeting := time.Date(2025, time.August, 18, 14, 0, 0, 0, time.Local)
fmt.Println(meeting.Hour(), meeting.Minute())
```

Output:

    2025-08-17 09:30:00 +0000 UTC
    2025 August 17
    Sunday
    February 1
    14 0

`time.Date` takes eight values, always in this order: year, month, day, hour, minute,
second, nanosecond (a billionth of a second, almost always `0`), and the time zone. Months
are constants, `time.January` to `time.December`, so you cannot mix up the month and the
day.

The time zone is called a **location**:

- **`time.UTC`** is the world's reference time, the same everywhere. Use it for dates
  where the clock does not matter, such as "the day a task was added".
- **`time.Local`** is the time zone your computer is set to. Use it for times a person
  reads off a clock, like a meeting at 14:00.

Go does not refuse a day that is too big. January 32 becomes February 1, as if you had
counted on past the end of the month. That is handy for date math, as you will see, but
it also means `time.Date` never tells you that a date was wrong. To check a date that a
user typed, use `time.Parse`, below.

## Turning a time into text

`Format` turns a time into a string. You tell it the shape you want with a **layout**:
an example of how one particular date should look. That date is always the same: Monday,
January 2, 2006, at 15:04:05. This is `exercises/35/03-format.go`, inside `main`:

```go
t := time.Date(2025, time.August, 17, 14, 5, 9, 0, time.UTC)

fmt.Println(t.Format("2006-01-02"))
fmt.Println(t.Format("02/01/2006"))
fmt.Println(t.Format("15:04"))
fmt.Println(t.Format("3:04 PM"))
fmt.Println(t.Format("2006-01-02 15:04:05"))
fmt.Println(t.Format("Monday, 2 January 2006"))
fmt.Println(t.Format("Mon 2 Jan"))

// A common mistake: letters are not a layout.
fmt.Println(t.Format("YYYY-MM-DD"))
```

Output:

    2025-08-17
    17/08/2025
    14:05
    2:05 PM
    2025-08-17 14:05:09
    Sunday, 17 August 2025
    Sun 17 Aug
    YYYY-MM-DD

`Format` looks for the parts of the reference date in your layout and puts the same part
of your time in their place. Everything else, such as `-`, `/`, `,` and spaces, is copied
as it is. The parts it knows:

| In the layout | Means | For 2025-08-17 14:05:09 |
|---------------|-------|-------------------------|
| `2006` | year | `2025` |
| `01` | month, two digits | `08` |
| `Jan` / `January` | month name | `Aug` / `August` |
| `02` | day, two digits | `17` |
| `2` | day | `17` |
| `Mon` / `Monday` | weekday name | `Sun` / `Sunday` |
| `15` | hour, 0 to 23 | `14` |
| `3` / `03` | hour, 1 to 12 | `2` / `02` |
| `04` | minute | `05` |
| `05` | second | `09` |
| `PM` | `AM` or `PM` | `PM` |

To remember the reference date, write it the American way, month first: `01/02 03:04:05PM
'06`. The numbers count 1, 2, 3, 4, 5, 6.

The last line of the output shows the most common mistake. `YYYY-MM-DD` is how many other
languages write a layout, but Go does not know those letters, so it copies them unchanged.
If a date comes out looking strange, check the layout against the table.

::: try-this
Add a line to `exercises/35/03-format.go` that prints the time as `17 Aug 2025, 2:05 PM`.
:::

## Turning text into a time

`time.Parse` is the other direction. It takes a layout, written the same way, and a
string, and returns a `time.Time` and an error. This is `exercises/35/04-parse.go`,
inside `main`:

```go
day, err := time.Parse("2006-01-02", "2025-08-17")
if err != nil {
	fmt.Println("Error:", err)
	return
}
fmt.Println(day)
fmt.Println(day.Weekday())

clock, err := time.Parse("15:04", "07:45")
if err != nil {
	fmt.Println("Error:", err)
	return
}
fmt.Println(clock.Hour(), clock.Minute())

// Text that does not match the layout gives an error.
_, err = time.Parse("2006-01-02", "17-08-2025")
fmt.Println("Error:", err)

_, err = time.Parse("2006-01-02", "2025-02-30")
fmt.Println("Error:", err)
```

Output:

    2025-08-17 00:00:00 +0000 UTC
    Sunday
    7 45
    Error: parsing time "17-08-2025" as "2006-01-02": cannot parse "17-08-2025" as "2006"
    Error: parsing time "2025-02-30": day out of range

- A part missing from the layout gets its zero: no clock means midnight. With no time
  zone in the text, the result is in UTC.
- Text in another shape is refused. Go expected four digits of year at the start, and
  found `17-0`.
- Unlike `time.Date`, `time.Parse` checks the date. February has no 30th, so it gives an
  error instead of moving on to March.

This makes `time.Parse` the right way to read a date that a user typed, or that was
stored in a file. Like `strconv.Atoi`, its error is meant for programmers. For a user,
wrap it in a message that shows the shape you expect, such as
`"17-08-2025" is not a date like 2025-08-17`.

## Amounts of time

A `time.Time` is a moment. An *amount* of time, such as "90 minutes", is a
`time.Duration`. The `time` package has constants for the units: `time.Nanosecond`,
`time.Millisecond`, `time.Second`, `time.Minute` and `time.Hour`. Multiply them to get the
amount you want. This is `exercises/35/05-durations.go`, inside `main`:

```go
fmt.Println(90 * time.Minute)
fmt.Println(1500 * time.Millisecond)

d := 2*time.Hour + 15*time.Minute
fmt.Println(d)
fmt.Println(d.Minutes())
fmt.Println(d.Hours())

// A number in a variable must be turned into a Duration first.
minutes := 45
wait := time.Duration(minutes) * time.Minute
fmt.Println(wait)

// ParseDuration reads text such as "1h20m" or "90s".
parsed, err := time.ParseDuration("1h20m")
if err != nil {
	fmt.Println("Error:", err)
	return
}
fmt.Println(parsed, parsed.Minutes())

_, err = time.ParseDuration("20 minutes")
fmt.Println("Error:", err)
```

Output:

    1h30m0s
    1.5s
    2h15m0s
    135
    2.25
    45m0s
    1h20m0s 80
    Error: time: unknown unit " minutes" in duration "20 minutes"

- A duration prints in a short form: `h`, `m` and `s`, and `ms` for milliseconds.
- `Minutes()` and `Hours()` give the amount as a `float64`, so `2h15m` is `2.25` hours.
- A `time.Duration` is a whole number underneath, a count of nanoseconds. `90 *
  time.Minute` works because `90` is a constant, which Go fits to any number type. `minutes`
  is an `int` variable, and Go does not mix number types, as Chapter 13 showed. So turn it
  into a duration first: `time.Duration(minutes) * time.Minute`.
- `time.ParseDuration` reads the short form back. It knows `h`, `m`, `s` and `ms`, but no
  spaces or whole words.

## Date math

Moments and amounts work together. This is `exercises/35/06-date-math.go`:

```go
const layout = "2006-01-02 15:04"

func main() {
	start := time.Date(2025, time.August, 17, 9, 30, 0, 0, time.UTC)

	end := start.Add(90 * time.Minute)
	fmt.Println("Ends:      ", end.Format(layout))
	fmt.Println("Length:    ", end.Sub(start))
	fmt.Println("Before:    ", start.Add(-15*time.Minute).Format(layout))

	fmt.Println("Next week: ", start.AddDate(0, 0, 7).Format(layout))
	fmt.Println("Next month:", start.AddDate(0, 1, 0).Format(layout))
	fmt.Println("Yesterday: ", start.AddDate(0, 0, -1).Format(layout))

	newYear := time.Date(2026, time.January, 1, 9, 30, 0, 0, time.UTC)
	days := int(newYear.Sub(start).Hours() / 24)
	fmt.Println("Days to new year:", days)

	fmt.Println(start.Before(end))
	fmt.Println(start.After(end))
	fmt.Println(end.Equal(start.Add(time.Hour + 30*time.Minute)))
}
```

Output:

    Ends:       2025-08-17 11:00
    Length:     1h30m0s
    Before:     2025-08-17 09:15
    Next week:  2025-08-24 09:30
    Next month: 2025-09-17 09:30
    Yesterday:  2025-08-16 09:30
    Days to new year: 137
    true
    false
    true

The methods, two by two:

- **`Add`** moves a time by a duration: a moment plus an amount is a moment. A negative
  duration moves it back.
- **`Sub`** is the other way round: one moment minus another is the amount between them,
  a `time.Duration`.
- **`AddDate(years, months, days)`** moves by calendar steps. It keeps the clock time, and
  uses the same moving-on as `time.Date`. One month after January 31 is "February 31",
  which becomes early March, so be careful with months near the end.
- **`Before`**, **`After`** and **`Equal`** compare two moments, and return a `bool`.

There is no method that counts days. `Sub` gives the duration, `Hours()` turns it into
hours, and dividing by 24 gives days. `int(...)` drops the part after the point, so
"136 days and 23 hours" counts as 136.

::: warn
Compare times with `Equal`, not `==`. A `time.Time` holds more than the moment: its
location, and for `time.Now`, that `m=` reading. 16:30 in Jakarta and 09:30 UTC on the
same day are the same moment, and `Equal` says `true`, but `==` says they differ. The
mini-project's tests compare dates with `Equal` for this reason.
:::

Two more things matter when you count days:

- **Use UTC.** A day in UTC is always 24 hours. In countries that move their clocks for
  summer, one local day a year has 23 hours and one has 25, and dividing by 24 can be one
  off. Indonesia does not move its clocks, but your users' computers might be elsewhere.
- **Count calendar days, not hours.** 23:00 today and 01:00 tomorrow are only 2 hours
  apart, so dividing gives 0 days, yet the second one is *tomorrow*. When a calendar day
  is what you mean, first make a copy of each time at midnight UTC on its own date:
  `time.Date(t.Year(), t.Month(), t.Day(), 0, 0, 0, 0, time.UTC)`. Then subtract.

## Weekdays

`Weekday()` gives a `time.Weekday`, which can be compared with the constants
`time.Sunday` to `time.Saturday`. This is `exercises/35/07-weekdays.go`:

```go
func isWeekend(t time.Time) bool {
	day := t.Weekday()
	return day == time.Saturday || day == time.Sunday
}

func main() {
	day := time.Date(2025, time.August, 13, 0, 0, 0, 0, time.UTC)

	for range 7 {
		label := "work day"
		if isWeekend(day) {
			label = "weekend"
		}
		fmt.Printf("%s  %-9s  %s\n", day.Format("2006-01-02"), day.Weekday(), label)
		day = day.AddDate(0, 0, 1)
	}
}
```

Output:

    2025-08-13  Wednesday  work day
    2025-08-14  Thursday   work day
    2025-08-15  Friday     work day
    2025-08-16  Saturday   weekend
    2025-08-17  Sunday     weekend
    2025-08-18  Monday     work day
    2025-08-19  Tuesday    work day

`AddDate(0, 0, 1)` steps to the next day, and the loop walks a week. `%-9s` pads the name
to nine characters, the length of `Wednesday`, so the last column lines up. `%s` works
for a weekday because it knows how to print itself as a name.

::: try-this
Change `exercises/35/07-weekdays.go` to print the whole of August 2025 and count the work
days. Start on August 1, and loop while `day.Month() == time.August`.
:::

## Homework

Homework starters are in `exercises/35/homework/`. Both are single files that run from
your `Go` folder, as usual.

::: homework
### Problem 1 — Date formats

Open `exercises/35/homework/01-formats.go`. Print the time `t` in five ways, one per line:
`2025-08-17`, `17/08/2025`, `Sunday, 17 August 2025`, `14:05` and `2:05 PM`. Use
`t.Format` with a layout for each, and do not type the numbers yourself.

### Problem 2 — Days between

Open `exercises/35/homework/03-days-between.go`. Take two dates from the command line, such
as `2025-08-17 2025-12-25`, and print the number of days between them, with their
weekdays. For those two dates, the program prints this.

Output:

    From Sunday 2025-08-17 to Thursday 2025-12-25: 130 days

The answer is never negative: swap the dates if the second one comes first. With the wrong
number of arguments, print a usage line to standard error and exit with code 2. For a
date that does not parse, print a clear message to standard error and exit with code 1.
:::

Stuck or done? Open the [homework solutions page](35-time-and-dates-solutions.html).

The chapter continues in [35a. Waiting, measuring and testing the clock](35a-waiting-measuring-testing.html).
