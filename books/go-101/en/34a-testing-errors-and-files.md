# 34a. Testing errors and files

Chapter 34 wrote tests that check a value, and tables that check many values at once.
This page tests the harder cases: a test that cannot go on after a failure, a function
that must refuse bad input, and code that writes files. It ends with a way to see which
lines your tests never ran.

Run the examples from your `Go` folder, as in Chapter 34.

## Errorf and Fatalf

`t.Errorf` marks the test as failed and **carries on**. That is usually what you want: if
several checks are wrong, you see all of them in one run.

Sometimes carrying on makes no sense. `exercises/34/examples/03-testing-errors/` has a
function that reads a percentage, such as `"85"` or `"85%"`, and returns an error for bad
text. In `percent.go`:

```go
// ErrOutOfRange means the number was not from 0 to 100.
var ErrOutOfRange = errors.New("percent must be from 0 to 100")

// Parse turns text such as "85" or "85%" into a number from 0 to 100.
func Parse(text string) (int, error) {
	text = strings.TrimSpace(text)
	text = strings.TrimSuffix(text, "%")

	number, err := strconv.Atoi(text)
	if err != nil {
		return 0, fmt.Errorf("%q is not a number", text)
	}
	if number < 0 || number > 100 {
		return 0, fmt.Errorf("%d: %w", number, ErrOutOfRange)
	}
	return number, nil
}
```

`ErrOutOfRange` is a sentinel error, and the `%w` wraps it, as Chapter 33 showed.
`strings.TrimSuffix` removes `%` from the end, if it is there.

The test for good input, in `percent_test.go`:

```go
	for _, tc := range tests {
		t.Run(tc.text, func(t *testing.T) {
			got, err := Parse(tc.text)
			if err != nil {
				t.Fatalf("Parse(%q) gave the error %v", tc.text, err)
			}
			if got != tc.want {
				t.Errorf("Parse(%q) = %d, want %d", tc.text, got, tc.want)
			}
		})
	}
```

If `Parse` returns an error, the number next to it means nothing, as Chapter 21a said.
Comparing it with `want` would only add a second, confusing message. `t.Fatalf` marks
the test as failed and **stops it** right there. In a subtest, only that subtest stops:
the other rows still run.

The rule of thumb:

- **`t.Errorf`** when the next checks still make sense.
- **`t.Fatalf`** when they do not: an error you did not expect, a file that could not be
  written, a slice too short to index.

`t.Error` and `t.Fatal`, without the `f`, do the same with a plain message, as
`fmt.Println` does compared with `fmt.Printf`.

## Testing errors

Good tests check the bad cases too. A function that should refuse bad input, but
quietly accepts it, is a bug. There are three things a test can want from an error, and
`percent_test.go` has one of each.

**No error.** That is `TestParseGood` above: `err != nil` is a failure.

**Some error, any kind.** Text that is not a number must give an error. Which message it
is does not matter here:

```go
func TestParseNotANumber(t *testing.T) {
	_, err := Parse("abc")
	if err == nil {
		t.Fatal("Parse(\"abc\") gave no error")
	}
}
```

**A particular error.** A number outside 0 to 100 must give `ErrOutOfRange`, and nothing
else. `errors.Is` from Chapter 33 checks that, and it looks through the wrapping:

```go
func TestParseOutOfRange(t *testing.T) {
	for _, text := range []string{"-1", "101", "150%"} {
		t.Run(text, func(t *testing.T) {
			_, err := Parse(text)
			if !errors.Is(err, ErrOutOfRange) {
				t.Errorf("Parse(%q) error = %v, want ErrOutOfRange", text, err)
			}
		})
	}
}
```

The table here is just a slice of strings, since each row needs nothing else. For
`"150%"`, the error's text is `150: percent must be from 0 to 100`, yet `errors.Is` still
finds `ErrOutOfRange` inside it. You could compare the error's text instead, but then the
test breaks whenever someone rewords the message. The sentinel is what callers check, so
it is what the test checks.

Now break `Parse`: delete the line with `strings.TrimSuffix`. Then go into the folder from
your `Go` folder, and run the tests:

```bash
cd exercises/34/examples/03-testing-errors
go test
```

Output:

    --- FAIL: TestParseGood (0.00s)
        --- FAIL: TestParseGood/85% (0.00s)
            percent_test.go:25: Parse("85%") gave the error "85%" is not a number
    --- FAIL: TestParseOutOfRange (0.00s)
        --- FAIL: TestParseOutOfRange/150% (0.00s)
            percent_test.go:46: Parse("150%") error = "150%" is not a number, want ErrOutOfRange
    FAIL
    exit status 1
    FAIL	percent	0.226s

Two rows fail, each with one clear line. `t.Fatalf` stopped the `85%` row before it could
add `Parse("85%") = 0, want 85`. The `150%` row shows why checking the kind of error
matters: it still got *an* error, just the wrong one. Put the line back before moving on.

::: try-this
Turn `TestParseNotANumber` into a table like `TestParseOutOfRange`, with the rows `"abc"`,
`""`, `"%"`, `"12.5"` and `"50%%"`. Before you run `go test -v`, decide for each row
whether `Parse` refuses it. The empty row has no name to show, so `go test` calls it
`#00`.
:::

## Tests that use files

Code that reads and writes files needs files to test with. Writing them into your own
folder is a bad idea: a test could overwrite something you care about, and leftover files
from the last run could make the next one pass when it should not.

`t.TempDir()` gives the test a new, empty folder of its own, somewhere in your computer's
temporary folder. Go deletes it, and everything in it, when the test ends. Every call gives
a different folder, so tests never see each other's files.

`exercises/34/examples/04-temp-dir/notes.go` saves notes to a file and loads them back:

```go
// Save writes the notes to a file, one per line.
func Save(filename string, notes []string) error {
	text := strings.Join(notes, "\n") + "\n"
	return os.WriteFile(filename, []byte(text), 0644)
}

// Load reads the notes back. Empty lines are skipped.
func Load(filename string) ([]string, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return nil, err
	}

	notes := []string{}
	for _, line := range strings.Split(string(data), "\n") {
		line = strings.TrimSpace(line)
		if line != "" {
			notes = append(notes, line)
		}
	}
	return notes, nil
}
```

The tests in `notes_test.go`:

```go
func TestSaveThenLoad(t *testing.T) {
	filename := filepath.Join(t.TempDir(), "notes.txt")
	want := []string{"buy milk", "call Arif"}

	err := Save(filename, want)
	if err != nil {
		t.Fatalf("Save: %v", err)
	}

	got, err := Load(filename)
	if err != nil {
		t.Fatalf("Load: %v", err)
	}
	if !slices.Equal(got, want) {
		t.Errorf("Load gave %q, want %q", got, want)
	}
}

func TestLoadMissingFile(t *testing.T) {
	filename := filepath.Join(t.TempDir(), "missing.txt")

	_, err := Load(filename)
	if !errors.Is(err, os.ErrNotExist) {
		t.Errorf("Load of a missing file: error = %v, want os.ErrNotExist", err)
	}
}
```

- `filepath.Join` from Chapter 31a builds a path inside the temporary folder.
- `TestSaveThenLoad` checks the two functions together: what `Save` writes, `Load` must
  read back the same. This **round trip** is the natural test for any pair of functions
  that write and read a format.
- Slices cannot be compared with `==`. `slices.Equal` from the `slices` package (Chapter
  24) says whether two slices have the same length and the same items in the same order.
  `%q` on a slice of strings prints each one in quotes: `["buy milk" "call Arif"]`.
- `TestLoadMissingFile` uses a name inside an empty folder, so the file is certain not
  to exist. The `os.ErrNotExist` check is the one from Chapter 31.

Go back up to your `Go` folder first. `03-testing-errors` is four levels down:

```bash
cd ../../../..
```

Then run them from this example's folder:

```bash
cd exercises/34/examples/04-temp-dir
go test -v
```

Output:

    === RUN   TestSaveThenLoad
    --- PASS: TestSaveThenLoad (0.00s)
    === RUN   TestLoadMissingFile
    --- PASS: TestLoadMissingFile (0.00s)
    PASS
    ok  	notes	0.241s

Look in the folder afterwards: no `notes.txt` was left behind.

## How much is tested?

`-cover` adds one more number to the result: how much of the code the tests ran.

```bash
go test -cover
```

Output:

    PASS
    coverage: 100.0% of statements
    ok  	notes	0.219s

100% means every line of `Save` and `Load` ran at least once during the tests. A lower
number points at code no test reached, often the error handling. But a line that ran is
not a line that was checked: a test with no `if` at all can reach 100%. Use the number to
find what you forgot, not as a score.

To see *which* lines no test reached, save the coverage to a file and open it as a page
in your browser. The quotes around each flag are needed in PowerShell, which would
otherwise split the argument at the dot, and do no harm on Ubuntu:

```bash
go test "-coverprofile=cover.out"
go tool cover -html="cover.out"
```

The page shows your code with the lines the tests ran in green and the others in red.

## Writing code that is easy to test

Some code is easy to test, and some is not. Compare two versions of a word counter:

- One reads a file name from `os.Args`, opens the file, counts the words, and prints the
  count.
- The other is a function `Count(s string) int`.

The second is easy: give it a string, check the number. To test the first, you would have
to run the whole program and read its output. So the habit is: **put the work in
functions that take values and return values**, and keep `main` thin. `main` reads the
arguments, calls the functions, and prints. The functions do the thinking, and the tests
check the functions. Packages help, as in this chapter: the work lives in a package with
tests, and `package main` only uses it.

The Part 7 mini-project is built this way. Its `tasks` package does all the work and has
the tests, and its `main.go` only handles the command line. When a module has packages
in several folders, run `go test ./...` from its top folder to test them all, the same way
`go vet ./...` checks them all in Chapter 25.

## Homework

Each homework problem is a module of its own in `exercises/34/homework/`. `cd` into its
folder and run `go test` there, as in this chapter. The starters all run. Some pass
because they check nothing yet, and some fail until you fix them.

::: homework
### Problem 1 — Average

Folder: `exercises/34/homework/03-average/`. Run `go test`: one row of the table fails.
Read the message, find the bug in `average.go`, and fix it. Then write `TestOfEmpty`,
which calls `Of` with an empty slice and uses `errors.Is` to check that the error is
`ErrEmpty`.

### Challenge — Visit counter

Folder: `exercises/34/homework/04-visit-counter/`. `counter.go` is finished: `Next`
reads a number from a file, adds 1, writes it back, and returns it. A missing file counts
as 0. Write the tests in `counter_test.go`, with every file inside `t.TempDir()`: the
first call returns 1 and the next ones count up, two files count separately, and a file
that holds `abc` gives an error. Then run `go test -cover`, and work out which lines no
test reached, with the coverage page from "How much is tested?".
:::

Stuck or done? Open the [homework solutions page](34a-testing-errors-and-files-solutions.html).

That is the end of Chapter 34. The next chapter is [Chapter 35 — Time and dates](35-time-and-dates.html).
