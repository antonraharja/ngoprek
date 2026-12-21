# 39. select and timeouts

The goroutines in the last three chapters ran until their work was done. Real programs
need to stop work early as well: a download that takes too long, a search the user no
longer wants, a tool that should finish politely when you press Ctrl+C.

This chapter gives you the first tools for that. **`select`** waits on several channels
at once. **Timeouts** give up when something takes too long. `default` lets a program
check a channel without waiting, and a **ticker** gives it a steady beat. Chapter 39a
then adds the **context**, which carries one message to every goroutine that is
working on a job: *stop now*.

## `select`: wait on several channels

A receive `<-ch` waits for one channel. `select` waits for several, and goes on with
whichever is ready first. This is `exercises/39/01-select.go`:

```go
func main() {
	tea := make(chan string)
	toast := make(chan string)

	go func() {
		time.Sleep(300 * time.Millisecond)
		tea <- "tea is ready"
	}()
	go func() {
		time.Sleep(100 * time.Millisecond)
		toast <- "toast is ready"
	}()

	for range 2 {
		select {
		case msg := <-tea:
			fmt.Println("Tea channel:", msg)
		case msg := <-toast:
			fmt.Println("Toast channel:", msg)
		}
	}
}
```

Output:

    Toast channel: toast is ready
    Tea channel: tea is ready

`select` looks like the `switch` from Chapter 16, but each `case` is a channel
operation. It waits until one of them can go ahead, runs that one case, and is done.
The others are not touched. Here the toast is ready after 100 milliseconds, so the
first `select` takes it, and the second `select`, in the next round of the loop, takes
the tea.

A plain receive on `tea` first would have waited 300 milliseconds for the tea while
the toast sat ready. `select` takes things in the order they actually happen.

If several cases are ready at the same moment, `select` picks one of them at random.
Do not count on the order of the cases.

## Giving up: `time.After`

`time.After(d)` returns a channel that gets one value after the duration `d`. Put it
in a `select` next to the real work, and you have a time limit. This is
`exercises/39/02-timeout.go`:

```go
// slowAnswer works for the given time, then sends its answer. The channel has
// room for one value, so the send never blocks, even if nobody is waiting any
// more.
func slowAnswer(work time.Duration) <-chan int {
	answer := make(chan int, 1)
	go func() {
		time.Sleep(work)
		answer <- 42
	}()
	return answer
}

// ask waits for an answer, but not for longer than limit.
func ask(work time.Duration, limit time.Duration) {
	select {
	case n := <-slowAnswer(work):
		fmt.Println("The answer is", n)
	case <-time.After(limit):
		fmt.Println("Gave up after", limit)
	}
}

func main() {
	ask(200*time.Millisecond, time.Second)
	ask(3*time.Second, time.Second)
}
```

Output:

    The answer is 42
    Gave up after 1s

The first answer takes 200 milliseconds, well inside the limit of one second. The
second would take three seconds, so after one second the `time.After` channel is
ready first, and `ask` gives up. `slowAnswer` and `time.After` are both called when
the `select` starts, so the work and the clock start together.

Look at the comment on `slowAnswer`. The channel is **buffered**, with room for one
value. When `ask` gives up, nobody will ever receive the answer. With an unbuffered
channel, the goroutine would wait at its send forever. That is a **goroutine leak**:
a goroutine that is stuck, and takes up memory, until the program ends. In a server
that runs for weeks, leaks add up. With a buffer of one, the send goes into the buffer
and the goroutine finishes, whether anyone is listening or not.

::: try-this
Open `exercises/39/02-timeout.go` and add a third call, `ask(time.Second, time.Second)`,
where the work and the limit are the same. Run it several times. Which line do you get?
Both are possible: when two cases are ready at nearly the same moment, either one can
win.
:::

## Not waiting: `default`

A `select` with a `default` case does not wait at all. If no other case is ready right
now, it runs `default` at once. This is `exercises/39/03-default.go`:

```go
// tryReceive takes a message if one is waiting, and does not wait otherwise.
func tryReceive(messages chan string) {
	select {
	case msg := <-messages:
		fmt.Println("Got:", msg)
	default:
		fmt.Println("Nothing yet.")
	}
}

// trySend sends if there is room, and reports if there is not.
func trySend(messages chan string, msg string) {
	select {
	case messages <- msg:
		fmt.Println("Sent:", msg)
	default:
		fmt.Println("Full, dropped:", msg)
	}
}

func main() {
	messages := make(chan string, 1)

	tryReceive(messages)
	trySend(messages, "hello")
	trySend(messages, "again")
	tryReceive(messages)
	tryReceive(messages)
}
```

Output:

    Nothing yet.
    Sent: hello
    Full, dropped: again
    Got: hello
    Nothing yet.

A `case` can send as well as receive. The channel has room for one message, so the
first send fits, and the second finds it full and is dropped. Everything in this
program happens in `main`, and nothing ever waits, so there is no deadlock.

Use `default` when waiting would be wrong, for example when dropping a progress
message is better than holding up the work. Most of the time, you want `select` to
wait, so leave `default` out.

## A steady beat: `time.NewTicker`

`time.After` fires once. A **ticker** fires again and again, at a steady interval,
on its channel `C`. This is `exercises/39/04-ticker.go`:

```go
func main() {
	ticker := time.NewTicker(500 * time.Millisecond)
	defer ticker.Stop()

	stop := time.After(2200 * time.Millisecond)
	start := time.Now()

	for {
		select {
		case <-ticker.C:
			fmt.Println("tick at", time.Since(start).Round(100*time.Millisecond))
		case <-stop:
			fmt.Println("Done.")
			return
		}
	}
}
```

Output:

    tick at 500ms
    tick at 1s
    tick at 1.5s
    tick at 2s
    Done.

`for` with `select` inside is the shape you will see most often: a loop that handles
whatever happens next, again and again, until one case ends it with `return`. Here the
ticker ticks every half second, and after 2.2 seconds the `stop` channel ends the loop.

`defer ticker.Stop()` turns the ticker off when the function returns. Stop every
ticker you make, so that it does not keep ticking for nobody.

The receive `<-ticker.C` throws the value away. A ticker sends the current time, but
here only the beat matters, as it did with `time.After`.

## Homework

Homework starters are in `exercises/39/homework/`. Run them from your `Go` folder. Each
one runs as it is, and prints a placeholder until you finish it.

::: homework
### Problem 1 — The fastest mirror

Open `exercises/39/homework/01-fastest-mirror.go`. The same file can be downloaded from
three mirrors, and `askMirror` is finished. Write `fastest`, which asks all three at once
and returns the name of the first mirror to answer, or `"none"` if no answer comes within
the limit. With one second, it prints `mirror B`. With 100 milliseconds, `none`.

### Problem 2 — Work until the bell

Open `exercises/39/homework/05-until-the-bell.go`. `work` does one step of a job, which
takes 200 milliseconds, and a bell rings after 500 milliseconds. Keep doing steps until
the bell rings, then print `Bell! Stopped after N steps.` Before each step, check the bell
with a `select` that has a `default` case, so that the check never waits.
:::

Stuck or finished? Open the [homework solutions page](39-select-and-context-solutions.html).

The chapter continues in [39a. Stopping work with context](39a-stopping-with-context.html).
