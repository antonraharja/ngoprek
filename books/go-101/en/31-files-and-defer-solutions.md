# 31. Files and defer — Homework solutions

The `.go` solution files are in `exercises/31/homework/solutions/`. Run each one from
`go-work`, as usual.

## Problem 1 — A shopping list file

**Problem.** Write a slice of items to a file, one numbered item per line.

**How to think about it.** This is the shape of `writeTable` from the chapter: create,
defer the close, wrap in a writer, loop, flush, close. Only the loop body changes. The
index from `range` starts at 0, and the list should start at 1, so print `i+1`.

**Worked solution.**

```go
func writeList(name string, items []string) error {
	f, err := os.Create(name)
	if err != nil {
		return err
	}
	defer f.Close()

	w := bufio.NewWriter(f)
	for i, item := range items {
		fmt.Fprintf(w, "%d. %s\n", i+1, item)
	}

	err = w.Flush()
	if err != nil {
		return err
	}
	return f.Close()
}
```

Output:

    1. rice
    2. eggs
    3. tea
    4. bananas

**Common mistakes.**

- Leaving out `w.Flush()`. The program prints nothing after the file is read back,
  because the file is empty: the text never left the writer.
- Forgetting the `\n` in the format. All four items end up on one line,
  `1. rice2. eggs3. tea4. bananas`.
- Writing `fmt.Fprintf(f, ...)` instead of `fmt.Fprintf(w, ...)`. It still works,
  because both are places you can write to, but it skips the writer and makes many
  small writes. Mixing the two is worse: text written to `f` arrives before text
  still waiting in `w`, so the lines come out of order.

## Problem 2 — The longest line

**Problem.** Find the longest line in a file, and its line number.

**How to think about it.** This is the "best so far" loop pattern from Chapter 20,
with lines from a scanner instead of numbers from a slice. Keep a line counter, and
two variables for the best: its number and its text. Compare the length of each
line with the length of the best so far. The scan loop is the one from
`printNumbered`, and the `scanner.Err()` check goes after it.

**Worked solution.**

```go
func longestLine(name string) (int, string, error) {
	f, err := os.Open(name)
	if err != nil {
		return 0, "", err
	}
	defer f.Close()

	scanner := bufio.NewScanner(f)
	number := 0
	bestNumber := 0
	best := ""
	for scanner.Scan() {
		number++
		line := scanner.Text()
		if len(line) > len(best) {
			bestNumber = number
			best = line
		}
	}

	err = scanner.Err()
	if err != nil {
		return 0, "", err
	}
	return bestNumber, best, nil
}
```

Output:

    Line 4 is the longest (37 bytes):
    and stops when there is nothing more.

`>` keeps the first line when two are equally long. With `>=`, the last one wins.

**Common mistakes.**

- Calling `scanner.Text()` twice in one round, or calling `scanner.Scan()` inside
  the loop body. Each `Scan` moves on to the next line, so a second call skips one.
- Forgetting to check `scanner.Err()`. The program still works on the poem, but if
  reading ever failed halfway, it would report the longest line of only part of the
  file, as if nothing had gone wrong.

## Problem 3 — A run counter

**Problem.** Count the lines in a file, treating a missing file as 0, and add a line
to the end.

**How to think about it.** Two separate jobs, so two functions. `countLines` is the
scan loop with a counter. The only new part is where the missing file is handled:
`os.Open` is where it is noticed, so the `errors.Is` check goes straight after it,
before the general `err != nil` check. The order matters: the general check would
catch the missing file too. `appendLine` is the function from the chapter, unchanged.

**Worked solution.**

```go
func countLines(name string) (int, error) {
	f, err := os.Open(name)
	if errors.Is(err, os.ErrNotExist) {
		return 0, nil
	}
	if err != nil {
		return 0, err
	}
	defer f.Close()

	scanner := bufio.NewScanner(f)
	count := 0
	for scanner.Scan() {
		count++
	}
	return count, scanner.Err()
}

func appendLine(name string, line string) error {
	f, err := os.OpenFile(name, os.O_APPEND|os.O_CREATE|os.O_WRONLY, 0644)
	if err != nil {
		return err
	}
	defer f.Close()

	_, err = fmt.Fprintln(f, line)
	if err != nil {
		return err
	}
	return f.Close()
}
```

Two runs:

    This is run 1.

    This is run 2.

`runs.txt` then holds:

    Run 1
    Run 2

`return count, scanner.Err()` returns the count with the error. If the error is not
`nil`, the caller does not use the count, as Chapter 21 explained.

**Common mistakes.**

- Leaving out `os.O_APPEND`. The file is written from its start, and each run writes
  over the first line. The file never has more than one line, so every run after the
  first says `This is run 2.`
- Leaving out `os.O_CREATE`. The first run fails, because there is no file yet:
  `open runs.txt: The system cannot find the file specified.`
- Using `os.ReadFile` and `strings.Split(text, "\n")` to count. A file that ends
  with a line ending gives one extra, empty part, so the count is one too high.

## Challenge — A folder report

**Problem.** Walk a folder tree, count the files, add up their sizes, and find the
largest one.

**How to think about it.** Start from `exercises/31/10-walk.go`, which already counts
and adds up. The largest file is another "best so far" pair: its path and its size.
Those variables live in `main`, and the function literal changes them, which is why
it is a literal and not a named function. Folders are skipped with `return nil`
before anything is counted.

**Worked solution.**

```go
root := filepath.Join("exercises", "31", "sample")
files := 0
var total int64
largestPath := ""
var largestSize int64

err := filepath.WalkDir(root, func(path string, d fs.DirEntry, err error) error {
	if err != nil {
		return err
	}
	if d.IsDir() {
		return nil
	}

	info, err := d.Info()
	if err != nil {
		return err
	}
	files++
	total += info.Size()
	if largestPath == "" || info.Size() > largestSize {
		largestPath = path
		largestSize = info.Size()
	}
	return nil
})
if err != nil {
	fmt.Println("Error:", err)
	return
}

fmt.Println("Files:  ", files)
fmt.Println("Total:  ", total, "bytes")
if files > 0 {
	fmt.Printf("Largest: %s (%d bytes)\n", largestPath, largestSize)
}
```

Output on Windows:

    Files:   4
    Total:   218 bytes
    Largest: exercises\31\sample\readme.txt (85 bytes)

`largestPath == ""` makes the first file the largest so far, even if it is empty.
The last `if` avoids printing a nonsense line for a folder with no files in it.

**Common mistakes.**

- Writing `largestSize := 0`. That makes it an `int`, and comparing it with
  `info.Size()` stops with `mismatched types int64 and int`. Declare it with
  `var largestSize int64`.
- Returning `fs.SkipDir` or an error for folders. That stops the walk going into
  them. Return `nil` to carry on.
- Forgetting `return nil` at the end of the function literal. Go stops with
  `missing return`, as for any function with a return type.

## Done?

You can now read, write and walk files. The next chapter gives your programs
instructions from the command line, so that the same program can work on any file
you name, and builds your first `.exe`.
