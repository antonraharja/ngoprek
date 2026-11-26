# 39. select, timeouts and context — Homework solutions

The `.go` solution files are in `exercises/39/homework/solutions/`. Run each one from the
`go-work` folder. Where a program prints from several goroutines, or depends on when you
press Ctrl+C, the output shown is one possible run.

## Problem 1 — The fastest mirror

**Problem.** Ask three mirrors at once, and take the first answer, or give up after a
limit.

**How to think about it.** "Whichever is ready first" is what `select` does. There are
four things to wait for: the three answer channels and a clock. That is one `select`
with four cases, and each case returns. Nothing else is needed: no loop, no WaitGroup.
The two mirrors that lose are never received from, but `askMirror` gives each channel a
buffer of one, so their goroutines can still send and finish.

**Worked solution.**

```go
// fastest asks the three mirrors, and waits at most limit.
func fastest(limit time.Duration) string {
	a := askMirror("mirror A", 400*time.Millisecond)
	b := askMirror("mirror B", 150*time.Millisecond)
	c := askMirror("mirror C", 900*time.Millisecond)

	select {
	case name := <-a:
		return name
	case name := <-b:
		return name
	case name := <-c:
		return name
	case <-time.After(limit):
		return "none"
	}
}
```

Output:

    With 1s: mirror B
    With 100ms: none

Mirror B answers after 150 milliseconds. With a limit of one second, it wins. With a
limit of 100 milliseconds, the clock is ready first.

**Common mistakes.**

- Receiving from the three channels one after another: `<-a`, then `<-b`, then `<-c`.
  That waits for mirror A first, whatever the others do, and the slowest mirror decides
  how long it takes.
- Calling `time.After(limit)` before the mirrors are asked, and then doing other slow
  work. The clock starts when `time.After` is called. Here it is called as the `select`
  starts, which is right.

## Problem 2 — A download with a time limit

**Problem.** Give the download a context with a time limit, chosen with a flag, and stop
when it is done.

**How to think about it.** Three changes, each one from the chapter. The flag is a
`flag.Duration`, as in Chapter 35. The context comes from `context.WithTimeout`, with
`defer cancel()` straight after. And `download` takes `ctx` as its first parameter, and
its `time.Sleep` becomes a `select` between `ctx.Done()` and `time.After`, exactly like
`countSlowly` in `exercises/39/05-with-timeout.go`. The error goes to stderr with an exit
code of 1, as in Chapter 32. `os.Exit` skips the deferred `cancel`, so call it first.

**Worked solution.**

```go
// download fetches the chunks one after another, and stops early if ctx is
// done.
func download(ctx context.Context) error {
	for i := 1; i <= chunks; i++ {
		select {
		case <-ctx.Done():
			return ctx.Err()
		case <-time.After(300 * time.Millisecond):
			fmt.Printf("chunk %d of %d\n", i, chunks)
		}
	}
	return nil
}

func main() {
	timeout := flag.Duration("timeout", time.Second, "how long to wait for the download")
	flag.Parse()

	ctx, cancel := context.WithTimeout(context.Background(), *timeout)
	defer cancel()

	err := download(ctx)
	if err != nil {
		fmt.Fprintln(os.Stderr, "Download stopped:", err)
		cancel() // os.Exit skips deferred calls
		os.Exit(1)
	}
	fmt.Println("Download complete.")
}
```

With the default of one second:

    chunk 1 of 8
    chunk 2 of 8
    chunk 3 of 8
    Download stopped: context deadline exceeded
    exit status 1

With `-timeout 3s`, all eight chunks arrive in 2.4 seconds, and the last line is
`Download complete.`

**Common mistakes.**

- Making the context inside `download`. The caller then cannot choose the limit, and
  cannot stop the download for any other reason, such as Ctrl+C. The context is made at
  the top, in `main`, and passed down.
- Keeping `time.Sleep` and checking `ctx.Err()` after it. That works, but the download
  only notices the deadline at the end of a chunk. With long chunks, the program would
  keep going well past its limit. A `select` stops at once.
- Writing `-timeout 3` without a unit. `flag.Duration` needs one, such as `3s`, and
  stops with `invalid value "3" for flag -timeout`.

## Problem 3 — A countdown you can stop

**Problem.** A countdown driven by a ticker, which Ctrl+C can stop.

**How to think about it.** Keep the `for` loop from the starter, which counts from 5 to
1. Only the wait changes: in place of `time.Sleep(time.Second)`, a `select` waits for
the next tick or for the context to be done. The number has already been printed when
the wait starts, so on Ctrl+C, `n` is the last number shown. The context comes from
`signal.NotifyContext`, as in `exercises/39/08-ctrl-c.go`.

**Worked solution.**

```go
func main() {
	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt)
	defer stop()

	ticker := time.NewTicker(time.Second)
	defer ticker.Stop()

	for n := 5; n >= 1; n-- {
		fmt.Println(n)

		select {
		case <-ctx.Done():
			fmt.Printf("Countdown stopped at %d.\n", n)
			return
		case <-ticker.C:
		}
	}
	fmt.Println("Liftoff!")
}
```

Left alone, it prints `5` to `1` a second apart, then `Liftoff!`. With Ctrl+C pressed
after `3`:

    5
    4
    3
    Countdown stopped at 3.

The `case <-ticker.C:` has an empty body. Receiving the tick is the whole point: it
means a second has passed, and the loop goes on to the next number.

**Common mistakes.**

- Keeping `time.Sleep(time.Second)` and adding a `select` with `default`. The `select`
  never waits, so Ctrl+C is only noticed between sleeps, and the program does not react
  for up to a second.
- Printing `n` after the `select`. Ctrl+C after `3` would then report the wrong number,
  or the first number would appear only after a second.

## Challenge — A pool with a progress line

**Problem.** A worker pool that Ctrl+C can stop, with `main` printing progress twice a
second.

**How to think about it.** Most of this is `exercises/39/07-pool-with-context.go`, with
`signal.NotifyContext` in place of `WithTimeout`. `doJob` waits `n` times 100
milliseconds or until the context is done. The worker returns when `doJob` fails. The
sender has a `select` so that it stops when the context is done, and always closes
`jobs`. A closer goroutine closes `results` once the workers are done.

The new part is in `main`. It has two things to wait for, a result and a tick, so it
loops with a `select` over both. It keeps count of the results, and the loop ends when
all twelve are in. How does `main` find out about Ctrl+C? It does not need to watch
`ctx.Done()` itself. After Ctrl+C, every worker returns, so the closer closes `results`,
and a receive from a closed channel gives `ok == false`. If that happens before all
twelve are done, the pool was stopped.

**Worked solution.**

```go
// doJob pretends to work for n times 100 milliseconds, and gives up if ctx is
// done first.
func doJob(ctx context.Context, n int) error {
	select {
	case <-ctx.Done():
		return ctx.Err()
	case <-time.After(time.Duration(n) * 100 * time.Millisecond):
		return nil
	}
}

func worker(ctx context.Context, jobs <-chan int, results chan<- int) {
	for n := range jobs {
		err := doJob(ctx, n)
		if err != nil {
			return
		}
		results <- n
	}
}

func sendJobs(ctx context.Context, jobs chan<- int) {
	defer close(jobs)
	for n := 1; n <= jobCount; n++ {
		select {
		case <-ctx.Done():
			return
		case jobs <- n:
		}
	}
}
```

and `main`, after starting four workers, the sender and the closer:

```go
ticker := time.NewTicker(500 * time.Millisecond)
defer ticker.Stop()

done := 0
for done < jobCount {
	select {
	case _, ok := <-results:
		if !ok {
			// Every worker has stopped before all the jobs were done.
			fmt.Printf("Stopped by Ctrl+C after %d of %d jobs.\n", done, jobCount)
			return
		}
		done = done + 1
	case <-ticker.C:
		fmt.Printf("progress: %d of %d done\n", done, jobCount)
	}
}

fmt.Printf("All %d jobs done.\n", jobCount)
fmt.Println("Took about", time.Since(start).Round(100*time.Millisecond))
```

Left alone, one run printed:

    progress: 4 of 12 done
    progress: 6 of 12 done
    progress: 8 of 12 done
    progress: 10 of 12 done
    All 12 jobs done.
    Took about 2.4s

The four workers start jobs 1 to 4. Each one that finishes takes the next job, and the
last one, job 12, ends at 2.4 seconds. Some jobs end at the same moment as a tick, such
as job 7 at one second, so a progress line can be one higher on your computer. With
Ctrl+C pressed after about 1.3 seconds:

    progress: 4 of 12 done
    progress: 6 of 12 done
    Stopped by Ctrl+C after 8 of 12 jobs.

`case _, ok := <-results:` is the two-value receive from Chapter 37, in a `select`. The
value, the job number, is not needed, so it goes to `_`.

**Common mistakes.**

- Writing `case r := <-results:` without `ok`. After Ctrl+C, `results` is closed, and a
  closed channel is always ready, so the `select` takes that case again and again,
  counting zeros, until `done` reaches 12. The program then claims `All 12 jobs done.`
- Adding `case <-ctx.Done():` in `main` and returning straight away. That works, but the
  count may be out of date, because a worker could still be handing over a finished
  job. Waiting for `results` to close means every worker has really stopped.
- Leaving the `select` out of `sendJobs`. After Ctrl+C, the workers stop taking jobs,
  the sender waits at its send forever, and `jobs` is never closed. Here the program
  ends anyway, but in a longer program that goroutine would leak.

## Done?

You can wait on several channels at once, give up on slow work, and stop a whole group
of goroutines with one context, from a timer or from Ctrl+C. That is the last piece of
Part 8. The [Duplicate Finder](project-07-duplicate-finder.html) puts it all together:
it walks a folder, compares files with a pool of workers, and stops cleanly when you
press Ctrl+C.
