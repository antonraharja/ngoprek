# 37. Channels — Homework solutions

The `.go` solution files are in `exercises/37/homework/solutions/`. Run each one from your `Go` folder.

## Problem 1 — Hand back a sum

**Problem.** A goroutine computes a sum and sends it to `main`.

**How to think about it.** This is the first example of the chapter with a different
function. Make the channel first, so that both sides can use it. The goroutine is a
function literal that sends the result of `sumUpTo(100)`. `main` prints its line and
then receives. The receive waits for the answer, so no `WaitGroup` is needed.

**Worked solution.**

```go
package main

import (
	"fmt"
	"time"
)

// sumUpTo adds 1 + 2 + ... + n, slowly.
func sumUpTo(n int) int {
	time.Sleep(300 * time.Millisecond)
	sum := 0
	for i := 1; i <= n; i++ {
		sum += i
	}
	return sum
}

func main() {
	answers := make(chan int)

	go func() {
		answers <- sumUpTo(100)
	}()

	fmt.Println("Working on it...")
	answer := <-answers
	fmt.Println("The sum of 1 to 100 is", answer)
}
```

Output:

    Working on it...
    The sum of 1 to 100 is 5050

`Working on it...` appears at once, and the answer about a third of a second later.

**Common mistakes.**

- Forgetting the `()` after the function literal. Go stops with
  `expression in go must be function call`.
- Writing `go sumUpTo(100)`. That runs the function in a goroutine, but its return
  value is thrown away. A goroutine cannot hand back a value with `return`. It has to
  send it.

## Problem 2 — Shopping list

**Problem.** A function sends every item and closes the channel. `main` prints them
with numbers.

**How to think about it.** `sendItems` only sends, so its parameter is `chan<- string`.
It loops over the items, sends each one, and calls `close(out)` after the loop, when
nothing more will come. `main` cannot know how many items there are by looking at the
channel, so it uses `for range`, which stops at the close. The number is a counter
that `main` keeps, as in Chapter 20.

**Worked solution.**

```go
package main

import "fmt"

// sendItems sends each item on out, then closes out.
func sendItems(items []string, out chan<- string) {
	for _, item := range items {
		out <- item
	}
	close(out)
}

func main() {
	items := []string{"rice", "eggs", "tea", "bananas"}

	list := make(chan string)
	go sendItems(items, list)

	number := 1
	for item := range list {
		fmt.Printf("%d. %s\n", number, item)
		number++
	}
	fmt.Println("That is all")
}
```

Output:

    1. rice
    2. eggs
    3. tea
    4. bananas
    That is all

There is only one sender, so the items arrive in the order they were sent.

**Common mistakes.**

- Forgetting `close(out)`. All four items print, then the loop waits for a fifth that
  never comes, and the program stops with
  `fatal error: all goroutines are asleep - deadlock!` and `[chan receive]`.
- Putting `close(out)` inside the loop. The first item is sent, the channel is closed,
  and the second send crashes with `panic: send on closed channel`.
- Calling `sendItems(items, list)` without `go`. Then `main` itself sends the first
  item, and nobody is receiving yet: a deadlock with `[chan send]`.

## Problem 3 — Fix the deadlock

**Problem.** The program sends three scores on an unbuffered channel, then receives
them, all in `main`.

**How to think about it.** Trace it as in Chapter 4. `main` reaches `scores <- 70`.
The channel is unbuffered, so the send waits for a receiver. The receiver is the loop
below, in `main` too, and `main` is stuck at the send, so the loop is never reached.
No other goroutine exists. That is a deadlock.

There are two ways out. Give the channel room for the values, so that the sends do not
need a receiver: a buffer of 3. Or let someone else send, so that `main` reaches the
loop while the sender waits: a goroutine.

**Worked solution.** Fix 1, a buffered channel. Only the `make` line changes:

```go
	scores := make(chan int, 3)
```

Fix 2, the sends in a goroutine, with the channel left unbuffered:

```go
	scores := make(chan int)

	go func() {
		scores <- 70
		scores <- 80
		scores <- 75
	}()
```

The solution file runs both fixes, one after the other, and each prints these lines.

Output:

    Score: 70
    Score: 80
    Score: 75
    Total: 225

Fix 1 works only because exactly three values are sent and the buffer holds three. With
a fourth score, it deadlocks again. Fix 2 needs no buffer of the right size, because the
receiver is running at the same time. It works as long as the receiver takes as many
values as are sent. That is why the chapter says a buffer is not a fix in general: it
only moves the limit.

**Common mistakes.**

- A buffer of 2. Two sends fit, the third waits, and the deadlock is back, now on the
  third send.
- Moving the receiving loop into a goroutine instead, and leaving the sends in `main`.
  That works too, but then `main` must wait for the loop to finish before it ends, or
  the scores may never print. Fix 2 avoids that, because `main` is the receiver.

## Challenge — Word lengths

**Problem.** A pipeline of three stages: words, word lengths, and printing.

**How to think about it.** Copy the shape of the chapter's pipeline. Each stage
receives from the channel before it, sends on the channel after it, and closes the one
it sends on when its input runs out. You need two channels: one of `string` from
`words` to `lengths`, and one of `wordLength` from `lengths` to `main`. The longest word
is the "keep the best so far" pattern from Chapter 20. Start with an empty
`wordLength`, and replace it whenever a longer word arrives.

**Worked solution.**

```go
package main

import (
	"fmt"
	"strings"
)

// wordLength is one word and how many letters it has.
type wordLength struct {
	word   string
	length int
}

// words sends each word of text on out, then closes out.
func words(text string, out chan<- string) {
	for _, w := range strings.Fields(text) {
		out <- w
	}
	close(out)
}

// lengths receives words from in, and sends each with its length to out.
func lengths(in <-chan string, out chan<- wordLength) {
	for w := range in {
		out <- wordLength{word: w, length: len(w)}
	}
	close(out)
}

func main() {
	text := "goroutines send values over channels to each other"

	wordsCh := make(chan string)
	lengthsCh := make(chan wordLength)

	go words(text, wordsCh)
	go lengths(wordsCh, lengthsCh)

	longest := wordLength{}
	for wl := range lengthsCh {
		fmt.Println(wl.word, wl.length)
		if wl.length > longest.length {
			longest = wl
		}
	}
	fmt.Println("Longest:", longest.word)
}
```

Output:

    goroutines 10
    send 4
    values 6
    over 4
    channels 8
    to 2
    each 4
    other 5
    Longest: goroutines

`len(w)` counts bytes, which is the same as letters for these English words (Chapter
12).

**Common mistakes.**

- Closing `wordsCh` in `lengths`. A stage closes only the channel it **sends** on. With
  `in <-chan string`, Go will not even let you: `close` on a receive-only channel does
  not compile.
- Giving both stages the same channel for input and output. Each link in the chain
  needs its own channel.
- Forgetting the `go` in front of `words` or `lengths`. The stage then runs in `main`,
  sends its first value, and waits for a receiver that has not started: a deadlock.

## Done?

You can pass values between goroutines with channels, close them to say you are done,
and chain goroutines into a pipeline. So far, every value has had one owner at a time.
The next chapter, **Sharing data safely**, looks at what goes wrong when several
goroutines change the same variable, and how a mutex prevents it.
