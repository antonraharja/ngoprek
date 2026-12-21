# 39. select and timeouts — Homework solutions

The `.go` solution files are in `exercises/39/homework/solutions/`. Run each one from
your `Go` folder.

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

## Problem 2 — Work until the bell

**Problem.** Keep doing steps of a job, and stop at the first check after the bell has
rung.

**How to think about it.** The program must not wait for the bell, because then it would
do no work at all. It must only *look* whether the bell has rung, and carry on if not.
That is a `select` with a `default` case: the bell case runs if the bell is ready, and
`default` runs straight away if it is not. Put that check at the top of a `for` loop
with no condition, and do one step after it. The loop ends with `return` in the bell
case. `bell` is made once, before the loop, so that the 500 milliseconds start at the
beginning and not at every check.

**Worked solution.**

```go
func main() {
	bell := time.After(500 * time.Millisecond)
	steps := 0

	for {
		select {
		case <-bell:
			fmt.Printf("Bell! Stopped after %d steps.\n", steps)
			return
		default:
			// The bell has not rung yet: go on working.
		}

		work()
		steps++
		fmt.Println("step", steps)
	}
}
```

Output:

    step 1
    step 2
    step 3
    Bell! Stopped after 3 steps.

The checks happen at 0, 200 and 400 milliseconds, before the bell, so three steps run.
The check after step 3, at 600 milliseconds, finds the bell ready. A step that has
started is always finished: the bell is only noticed between steps.

**Common mistakes.**

- Leaving out `default`. Then the `select` waits for the bell at the first check, and the
  program prints `Bell! Stopped after 0 steps.`
- Writing `case <-time.After(500 * time.Millisecond):` inside the loop instead of using
  `bell`. Each check then starts a new clock, which is never ready because `default`
  runs first, and the loop never ends. Stop it with Ctrl+C.

## Done?

You can wait on several channels at once, give up on slow work, check a channel without
waiting, and keep a steady beat with a ticker. Chapter 39 continues in
[39a. Stopping work with context](39a-stopping-with-context.html), which stops a whole
group of goroutines at once.
