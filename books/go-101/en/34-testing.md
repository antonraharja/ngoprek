# 34. Testing with go test

How do you know a function works? So far, you ran the program and looked at what it
printed. That works once. But every time you change the code, you would have to run it
again, try all the cases again, and read all the output again. Nobody does that for long,
so mistakes creep back in unnoticed.

A **test** is a small piece of code that does the checking for you. It calls your
function with an input, compares the answer with the one you expect, and complains if
they differ. Go has testing built in: the `testing` package to write tests, and the
command `go test` to run them. This chapter shows how to write tests, how to run them,
and how to check many cases with one table. Chapter 34a then tests the cases that matter
most: the errors, and code that writes files.

## A first test

Tests live next to the code they test, in the same folder and the same package. Here is
`exercises/34/examples/01-first-test/`:

    01-first-test/
        go.mod
        words.go
        words_test.go

`words.go` is an ordinary package with two functions, as in Chapter 25:

```go
package words

import "strings"

// Count returns the number of words in s. Words are separated by spaces,
// tabs or line endings.
func Count(s string) int {
	return len(strings.Fields(s))
}

// Shout returns s in upper case with "!" added.
func Shout(s string) string {
	return strings.ToUpper(s) + "!"
}
```

`words_test.go` holds the tests:

```go
package words

import "testing"

func TestCount(t *testing.T) {
	got := Count("the quick brown fox")
	if got != 4 {
		t.Errorf("Count(\"the quick brown fox\") = %d, want 4", got)
	}

	got = Count("  two   words  ")
	if got != 2 {
		t.Errorf("Count(\"  two   words  \") = %d, want 2", got)
	}
}

func TestShout(t *testing.T) {
	got := Shout("hello")
	if got != "HELLO!" {
		t.Errorf("Shout(\"hello\") = %q, want %q", got, "HELLO!")
	}
}
```

Four rules make this a test file:

- **The file name ends in `_test.go`.** `go test` reads these files. `go run` and
  `go build` leave them out, so tests never end up in your program.
- **It has the same `package` line** as the code it tests, `package words`. Because it is
  the same package, a test can call lower case names too, which other packages cannot.
- **It imports `testing`.**
- **Each test is a function whose name starts with `Test`**, followed by a capital letter,
  and that takes one parameter, `t *testing.T`. It returns nothing.

The body is plain Go: call the function, and check the answer with `if`. When the answer
is wrong, `t.Errorf` reports it. It takes a format, like `fmt.Printf`, and marks the test
as failed. The `\"` inside the message is a quote mark inside a string, as in Chapter 12.

The message follows a habit that Go programmers share: **the call, what it gave, and what
was wanted**, as in `Shout("hello") = "HELLO?", want "HELLO!"`. When a test fails months
later, that line alone tells you what went wrong, without opening the test file. `%q`
puts quotes around strings, so that a stray space or an empty string is easy to see.

## Running the tests

`go test` works on the package in the current folder, which must be inside a module, like
`go run .` in Chapter 25. So go into the folder first. Each example is a folder with
several files and a `go.mod`, so the easiest way to have them is the zip from Chapter 6.
From your `Go` folder:

```bash
cd exercises/34/examples/01-first-test
go test
```

Output:

    PASS
    ok  	words	0.215s

`PASS` means every test passed. The last line names the package, `words`, and how long
it took. That time is different on every run, and on your computer.

When everything passes, `go test` says little. To see each test, add `-v` ("verbose"):

```bash
go test -v
```

Output:

    === RUN   TestCount
    --- PASS: TestCount (0.00s)
    === RUN   TestShout
    --- PASS: TestShout (0.00s)
    PASS
    ok  	words	0.198s

`=== RUN` is printed when a test starts, and `--- PASS` when it ends. Go finds the tests
by their names: every `Test` function in every `_test.go` file of the folder. You never
call them yourself.

## A failing test

A test is only useful if it fails when the code is wrong. Make it wrong on purpose. In
`words.go`, change `"!"` to `"?"` in `Shout`, and run `go test` again.

Output:

    --- FAIL: TestShout (0.00s)
        words_test.go:22: Shout("hello") = "HELLO?", want "HELLO!"
    FAIL
    exit status 1
    FAIL	words	0.231s

Read it from the top:

- `--- FAIL: TestShout` names the test that failed. `TestCount` passed, and a passing
  test prints nothing without `-v`.
- `words_test.go:22` is the file and line of the `t.Errorf` call, followed by its message.
- `FAIL` at the end, and the exit code `1`, mean that at least one test failed. A script
  can check that exit code, as Chapter 32 explained.

Change `"?"` back to `"!"`, and the tests pass again.

::: try-this
Break `Count` instead: change it to return `len(strings.Split(s, " "))`. Run `go test`.
Which of the two checks in `TestCount` fails, and why does the other one pass? Put it back
afterwards.
:::

When you are done in this folder, go back up to your `Go` folder. The folder is four
levels down:

```bash
cd ../../../..
```

## Table-driven tests

`TestCount` checks two cases with two `if` blocks that look almost the same. With ten
cases, that is ten copies. Go programmers write it differently: they put the cases in a
**table**, a slice with one row per case, and loop over it with one `if`. This is
`exercises/34/examples/02-table-test/`. The function in `grade.go` turns a score into a
letter:

```go
// Letter turns a score from 0 to 100 into a letter grade.
func Letter(score int) string {
	switch {
	case score >= 90:
		return "A"
	case score >= 80:
		return "B"
	case score >= 70:
		return "C"
	case score >= 60:
		return "D"
	default:
		return "F"
	}
}
```

And `grade_test.go` tests it with a table:

```go
func TestLetter(t *testing.T) {
	tests := []struct {
		name  string
		score int
		want  string
	}{
		{"top score", 100, "A"},
		{"lowest A", 90, "A"},
		{"just below A", 89, "B"},
		{"lowest C", 70, "C"},
		{"lowest D", 60, "D"},
		{"just below D", 59, "F"},
		{"zero", 0, "F"},
	}

	for _, tc := range tests {
		t.Run(tc.name, func(t *testing.T) {
			got := Letter(tc.score)
			if got != tc.want {
				t.Errorf("Letter(%d) = %q, want %q", tc.score, got, tc.want)
			}
		})
	}
}
```

Two things are new here.

**A struct with no name.** `[]struct { ... }` is a slice of structs whose type is written
right where it is used, without a `type` line. The table is the only place that needs
this type, so it gets no name. Each row in the second pair of braces fills the fields in
order: `{"lowest A", 90, "A"}` sets `name`, `score` and `want`. The loop variable is
usually called `tc`, for "test case".

**`t.Run`** runs one row as a **subtest**, with its own name. The test itself is a
function literal, as in Chapter 31a. Its parameter is also called `t`: inside, `t` means
the subtest. Each row passes or fails on its own, and its name shows up in the output:

```bash
cd exercises/34/examples/02-table-test
go test -v
```

Output:

    === RUN   TestLetter
    === RUN   TestLetter/top_score
    === RUN   TestLetter/lowest_A
    === RUN   TestLetter/just_below_A
    === RUN   TestLetter/lowest_C
    === RUN   TestLetter/lowest_D
    === RUN   TestLetter/just_below_D
    === RUN   TestLetter/zero
    --- PASS: TestLetter (0.00s)
        --- PASS: TestLetter/top_score (0.00s)
        --- PASS: TestLetter/lowest_A (0.00s)
        --- PASS: TestLetter/just_below_A (0.00s)
        --- PASS: TestLetter/lowest_C (0.00s)
        --- PASS: TestLetter/lowest_D (0.00s)
        --- PASS: TestLetter/just_below_D (0.00s)
        --- PASS: TestLetter/zero (0.00s)
    PASS
    ok  	grade	0.204s

A subtest's full name is the test's name, a `/`, and the row's name, with spaces turned
into `_`.

Adding a case is now one line. Look at which cases the table holds: `90` and `89`, `60`
and `59`. Mistakes hide at the **edges**, where the answer changes. Writing `>` where
`>=` was meant gets `85` right and `90` wrong. A good table tests each edge from both
sides, plus the very top and bottom.

## Running only some tests

`-run` picks which tests to run. It takes part of a test's name, and runs the tests whose
name contains it. For a subtest, give the test's name, a `/`, and part of the row's name:

```bash
go test -v -run TestLetter/lowest
```

Output:

    === RUN   TestLetter
    === RUN   TestLetter/lowest_A
    === RUN   TestLetter/lowest_C
    === RUN   TestLetter/lowest_D
    --- PASS: TestLetter (0.00s)
        --- PASS: TestLetter/lowest_A (0.00s)
        --- PASS: TestLetter/lowest_C (0.00s)
        --- PASS: TestLetter/lowest_D (0.00s)
    PASS
    ok  	grade	0.187s

This is handy when one row fails: run just that row while you fix it. Write the
underscores, as in the output: `-run TestLetter/just_below_D`.

::: warn
A `-run` that matches nothing is not an error. Mistype the name, and `go test` runs no
tests at all, prints `testing: warning: no tests to run`, and still says `ok`. Use `-v`
with `-run`, so that you can see what really ran.
:::

Go back up to your `Go` folder with `cd ../../../..` before the next example.

## Homework

Each homework problem is a module of its own in `exercises/34/homework/`. `cd` into its
folder and run `go test` there, as in this chapter. The starters all run. Some pass
because they check nothing yet, and some fail until you fix them.

::: homework
### Problem 1 — Clamp test

Folder: `exercises/34/homework/01-clamp-test/`. `clamp.go` is finished: `Clamp(x, lo, hi)`
keeps `x` inside the range from `lo` to `hi`. In `clamp_test.go`, write `TestClamp`
with three checks using `t.Errorf`: a value inside the range, one below it, and one above
it. Each message shows the call, what it gave, and what was wanted. Then break `Clamp`
on purpose, and see your test catch it.

### Problem 2 — Leap years

Folder: `exercises/34/homework/02-leap-table/`. `leap.go` is finished. Turn the single
check in `leap_test.go` into a table-driven test with `t.Run`. Each row has a name, a
year, and the answer. Cover at least 2024 (leap), 2023 (not), 1900 (not, divides by
100) and 2000 (leap, divides by 400). Then use `-run` to run only the row for 1900.
:::

Stuck or done? Open the [homework solutions page](34-testing-solutions.html).

The chapter continues in [34a. Testing errors and files](34a-testing-errors-and-files.html).
