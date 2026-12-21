# 34. Testing with go test — Homework solutions

The solutions are in `exercises/34/homework/solutions/`, one module per problem. Go into a
solution's folder to run its tests, for example:

```bash
cd exercises/34/homework/solutions/01-clamp-test
go test -v
```

That folder is five levels down, so `cd ../../../../..` takes you back to your `Go` folder.

## Problem 1 — Clamp test

**Problem.** Test `Clamp` with three checks: inside the range, below it, and above it.

**How to think about it.** Each check is the same three steps as `TestCount` in the
chapter: call, compare, report. Pick values whose answers you know without running the
code: `5` in `0` to `10` stays `5`, `-3` becomes `0`, and `99` becomes `10`. Reuse one
`got` variable with `=` after the first `:=`. The message names the call, the result, and
the answer wanted.

**Worked solution.**

```go
func TestClamp(t *testing.T) {
	got := Clamp(5, 0, 10)
	if got != 5 {
		t.Errorf("Clamp(5, 0, 10) = %d, want 5", got)
	}

	got = Clamp(-3, 0, 10)
	if got != 0 {
		t.Errorf("Clamp(-3, 0, 10) = %d, want 0", got)
	}

	got = Clamp(99, 0, 10)
	if got != 10 {
		t.Errorf("Clamp(99, 0, 10) = %d, want 10", got)
	}
}
```

With `-v`, `go test` prints this.

Output:

    === RUN   TestClamp
    --- PASS: TestClamp (0.00s)
    PASS
    ok  	clamp	0.193s

To check the test itself, break `Clamp`: change `return hi` to `return x`. The third check
then fails with `Clamp(99, 0, 10) = 99, want 10`, and the other two still pass.

**Common mistakes.**

- Writing `got := ...` a second time. Go stops with `no new variables on left side of :=`.
  The second and third calls use `=`.
- A message like `wrong answer`. It fails at the right moment, but you then have to open
  the test to find out which call failed and what it gave.
- Only testing the value inside the range. That passes even if `Clamp` just returns `x`,
  so the test proves nothing about clamping.

## Problem 2 — Leap years

**Problem.** Turn one check into a table-driven test, and run one row with `-run`.

**How to think about it.** The struct for a row needs a field for each thing that changes
from case to case: a name, the year, and the answer. That makes `want` a `bool`. The loop
and `t.Run` are the ones from `TestLetter`, with `%t` in the message, the format verb for
a `bool`. The four rows cover the four ways through `IsLeap`: one per `return`, plus a year
that does not divide by 4 at all.

**Worked solution.**

```go
func TestIsLeap(t *testing.T) {
	tests := []struct {
		name string
		year int
		want bool
	}{
		{"divides by 4", 2024, true},
		{"does not divide by 4", 2023, false},
		{"divides by 100", 1900, false},
		{"divides by 400", 2000, true},
	}

	for _, tc := range tests {
		t.Run(tc.name, func(t *testing.T) {
			got := IsLeap(tc.year)
			if got != tc.want {
				t.Errorf("IsLeap(%d) = %t, want %t", tc.year, got, tc.want)
			}
		})
	}
}
```

To run only the 1900 row, give the subtest's name with underscores:

```bash
go test -v -run TestIsLeap/divides_by_100
```

Output:

    === RUN   TestIsLeap
    === RUN   TestIsLeap/divides_by_100
    --- PASS: TestIsLeap (0.00s)
        --- PASS: TestIsLeap/divides_by_100 (0.00s)
    PASS
    ok  	leap	0.188s

**Common mistakes.**

- `-run TestIsLeap/divides by 100`, with spaces. The terminal splits it into separate
  arguments, and `go test` complains about them. Use the underscores, as the `-v` output
  shows.
- `-run divides_by_100` without the test name. The first part is matched against the
  test's name, `TestIsLeap`, which does not contain it, so nothing runs and you only get
  `testing: warning: no tests to run`.
- Leaving out 1900 or 2000. Those are the rows that test the two special rules, and they
  are the ones a wrong `IsLeap` usually gets wrong.

## Done?

You can now write a test, run it, and check many cases with one table. [Chapter
34a](34a-testing-errors-and-files.html) tests errors and files, and shows how much of your
code the tests reach.
