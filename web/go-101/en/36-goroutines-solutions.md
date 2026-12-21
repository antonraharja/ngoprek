# 36. Goroutines — Homework solutions

The `.go` solution files are in `exercises/36/homework/solutions/`. Run each one from
your `Go` folder. The output of a program with goroutines is one possible run. Yours may
come in a different order.

## Problem 1 — Three greeters

**Problem.** Three goroutines, each greeting with its own number, and a last line once
all three are done.

**How to think about it.** Three of the same job with a different number is a loop. In
the loop, `wg.Go` starts each call in its own goroutine. `sayHello` takes a number, so
wrap the call in a function literal. After the loop, `wg.Wait()` holds `main` back
until all three are done, and only then does the last line print.

**Worked solution.**

```go
package main

import (
	"fmt"
	"sync"
)

func sayHello(n int) {
	fmt.Println("Hello from goroutine", n)
}

func main() {
	var wg sync.WaitGroup
	for n := 1; n <= 3; n++ {
		wg.Go(func() {
			sayHello(n)
		})
	}
	wg.Wait()
	fmt.Println("All greeters finished")
}
```

One possible run.

Output:

    Hello from goroutine 3
    Hello from goroutine 1
    Hello from goroutine 2
    All greeters finished

The three greetings come in any order. `All greeters finished` is always last.

**Common mistakes.**

- Writing `wg.Go(sayHello(n))`. That *calls* `sayHello` right away, in `main`, and
  hands its result to `wg.Go`. Since `sayHello` returns nothing, Go stops with
  `sayHello(n) (no value) used as value`. Hand over a function, not a call.
- Putting `wg.Wait()` inside the loop. Then `main` waits for each goroutine before it
  starts the next one, and nothing runs at the same time.

## Problem 2 — Wait for them

**Problem.** `main` must wait for three goroutines it already starts.

**How to think about it.** The three `go` lines start the work but leave no way to
wait for it. Replace each `go report(...)` with `wg.Go(func() { report(...) })`, and
call `wg.Wait()` before the last line. A function literal this short can sit on one
line.

**Worked solution.**

```go
package main

import (
	"fmt"
	"sync"
	"time"
)

func report(room string) {
	time.Sleep(200 * time.Millisecond)
	fmt.Println(room, "is clean")
}

func main() {
	var wg sync.WaitGroup
	wg.Go(func() { report("Kitchen") })
	wg.Go(func() { report("Bedroom") })
	wg.Go(func() { report("Bathroom") })
	wg.Wait()

	fmt.Println("All reports in")
}
```

One possible run.

Output:

    Bathroom is clean
    Kitchen is clean
    Bedroom is clean
    All reports in

**Common mistakes.**

- Keeping the `go` and adding `wg.Go` as well: `wg.Go(func() { go report("Kitchen") })`.
  The function literal starts *another* goroutine and returns at once, so the count
  drops to zero before the report is done. `wg.Go` already starts the goroutine.
- Using `time.Sleep(300 * time.Millisecond)` in `main`. It happens to be long enough
  here, but if a report took longer, it would be lost.

## Problem 3 — Breakfast

**Problem.** Three jobs that take 0.5, 0.4 and 0.3 seconds should take about 0.5
seconds together.

**How to think about it.** The jobs do not depend on each other: the egg does not need
the water. So each can run in its own goroutine. The timer starts before the first job
and stops after `wg.Wait()`, so it measures the whole breakfast. The total is the time
of the slowest job, because the others finish while it is still going.

**Worked solution.**

```go
package main

import (
	"fmt"
	"sync"
	"time"
)

// cook pretends to do a kitchen job that takes the given time.
func cook(job string, d time.Duration) {
	time.Sleep(d)
	fmt.Println("Finished:", job)
}

func main() {
	start := time.Now()

	var wg sync.WaitGroup
	wg.Go(func() { cook("boil the water", 500*time.Millisecond) })
	wg.Go(func() { cook("fry the egg", 400*time.Millisecond) })
	wg.Go(func() { cook("toast the bread", 300*time.Millisecond) })
	wg.Wait()

	fmt.Println("Breakfast took", time.Since(start).Round(100*time.Millisecond))
}
```

Output:

    Finished: toast the bread
    Finished: fry the egg
    Finished: boil the water
    Breakfast took 500ms

Here the order is the same on almost every run, because the jobs take clearly
different times. The shortest job finishes first.

**Common mistakes.**

- Printing the time before `wg.Wait()`. The goroutines have only just started, and the
  program reports `Breakfast took 0s`.

## Challenge — Line counter

**Problem.** Count the lines of several files at once, and print the answers in the
original order.

**How to think about it.** This is the "one slot each" pattern from the chapter. Make
the `results` slice with one `result` per file **before** starting any goroutine. The
goroutine for file `i` writes only `results[i]`, so no two goroutines touch the same
element. A file can fail, so each slot holds the count *and* the error. After
`wg.Wait()`, every slot is filled, and a plain loop prints them in order and adds up
the total.

**Worked solution.**

```go
package main

import (
	"fmt"
	"os"
	"strings"
	"sync"
)

// countLines returns how many lines the file has.
func countLines(path string) (int, error) {
	data, err := os.ReadFile(path)
	if err != nil {
		return 0, err
	}
	return strings.Count(string(data), "\n"), nil
}

// result holds the answer for one file.
type result struct {
	lines int
	err   error
}

func main() {
	files := []string{
		"exercises/36/01-one-after-another.go",
		"exercises/36/04-waitgroup.go",
		"exercises/36/07-one-slot-each.go",
		"exercises/36/missing.go",
	}

	results := make([]result, len(files))

	var wg sync.WaitGroup
	for i, path := range files {
		wg.Go(func() {
			n, err := countLines(path)
			results[i] = result{lines: n, err: err}
		})
	}
	wg.Wait()

	total := 0
	for i, path := range files {
		r := results[i]
		if r.err != nil {
			fmt.Printf("%s: %v\n", path, r.err)
			continue
		}
		fmt.Printf("%s: %d lines\n", path, r.lines)
		total += r.lines
	}
	fmt.Println("Total:", total, "lines")
}
```

Output:

    exercises/36/01-one-after-another.go: 26 lines
    exercises/36/04-waitgroup.go: 33 lines
    exercises/36/07-one-slot-each.go: 36 lines
    exercises/36/missing.go: open exercises/36/missing.go: The system cannot find the file specified.
    Total: 95 lines

On Ubuntu, the line for the missing file ends in `no such file or directory`. The counts
are for the files as they come with the book. If you changed a file in a "Try this",
your count for it will differ. The output is in the same order on every run, even though
the goroutines finish in any order.

**Common mistakes.**

- Printing inside the goroutine. It works, but the lines come out in a different order
  each time, and the total has to be added up somewhere shared. Keep the goroutine's
  job small: compute, store in its slot, return.
- Adding to `total` inside the goroutines with `total += n`. Several goroutines then
  change the same variable, and the total can come out wrong. Chapter 38 shows why.
- Stopping the whole program at the first error. One missing file should not hide the
  counts of the others.

## Done?

You can start goroutines, wait for them, and collect their answers in slots. The next
chapter, **Channels**, lets goroutines send values to each other while they run.
