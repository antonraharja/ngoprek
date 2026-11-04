# 18. Loops — Homework solutions

The `.go` solution files are in `exercises/18/homework/solutions/`.

## Problem 1 — Count to 20

**Problem.** Print 1 through 20 with a `for` that has only a condition.

**How to think about it.** This form needs a start value before the loop, a
stop condition, and an update inside the body. Start at 1, stop past 20, add 1
each round.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	i := 1
	for i <= 20 {
		fmt.Println(i)
		i++
	}
}
```

**Common mistakes.**

- Forgetting `i++`. The condition stays true forever, so the loop never ends.
  Press **Ctrl + C** to stop it.
- Using `i < 20`, then missing 20. `<=` includes the endpoint.

## Problem 2 — Multiplication table of 7

**Problem.** Print `7 * i = result` for `i` from 1 to 12.

**How to think about it.** A three-part `for` from 1 to 12. Each round prints a
line from `i` and `7*i`.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	for i := 1; i <= 12; i++ {
		fmt.Printf("7 * %d = %d\n", i, 7*i)
	}
}
```

**Common mistakes.**

- Writing `i < 12`. That stops at 11 and misses the last line.
- Confusing `7*i` (printed) with `i` (the counter).

## Problem 3 — Stop at the threshold

**Problem.** Add 1, 2, 3, ... to a total. Stop once it exceeds 100. Print the
counter and the total.

**How to think about it.** Two variables: a counter that grows by 1 each round,
and a total that grows by the counter. The exit, `total > 100`, fits inside as
`if` with `break`, which suits a bare `for`. Both variables are declared before
the loop, because the last line prints them after it.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	i := 1
	total := 0

	for {
		total += i
		if total > 100 {
			break
		}
		i++
	}

	fmt.Printf("Stopped at i = %d with total = %d\n", i, total)
}
```

The sum `1+2+...+14 = 105` is the first total over 100, so the output is:

    Stopped at i = 14 with total = 105

**Common mistakes.**

- Writing `i++` *before* adding to `total`. That adds the *next* `i`, not the
  current one. Order them on purpose.
- Putting the `break` after `i++`. Then the printed `i` is one past the value
  that pushed the total over 100. Either works; be deliberate.
- Writing `for i := 1; ; i++` and then printing `i` after the loop. A variable
  declared in the `for` line does not exist after the loop, and Go stops with
  `undefined: i`.

## Challenge — Sum 1..N

**Problem.** Read `n`, sum 1..n with a `for` loop, compare with the formula
`n * (n + 1) / 2`.

**How to think about it.** A `for` loop from 1 up to and including `n` adds
each counter to a total. The formula for the first `n` positive whole numbers
is `n * (n + 1) / 2`. Print both, confirm they match.

**Worked solution.**

```go
package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	reader := bufio.NewReader(os.Stdin)

	fmt.Print("Enter a positive whole number n: ")
	text, _ := reader.ReadString('\n')
	n, _ := strconv.Atoi(strings.TrimSpace(text))

	total := 0
	for i := 1; i <= n; i++ {
		total += i
	}

	fmt.Printf("Sum from 1 to %d is %d\n", n, total)
	fmt.Println("Formula gives", n*(n+1)/2)
}
```

Output, typing `10`:

    Enter a positive whole number n: 10
    Sum from 1 to 10 is 55
    Formula gives 55

Both numbers are ints, so `/` is whole number division. Here that is safe,
because `n * (n + 1)` is always even. Typing text gives `0`, as Chapter 15
warned, and the loop does not run at all:

    Enter a positive whole number n: abc
    Sum from 1 to 0 is 0
    Formula gives 0

**Common mistakes.**

- Writing `i < n`. That stops at `n - 1` and gives the wrong answer. Use
  `i <= n` to include `n`.
- Forgetting to set `total` to `0` before the loop. Declaring it inside the
  loop is also wrong, since it starts again from `0` each round and does not
  exist afterwards.
- Writing the formula without parentheses. Order of operations matters, and
  `1/2` is `0` in whole number division:

```go
n := 10
fmt.Println(n*n + 1/2) // 100
```

## Done?

You can now repeat work with every form of `for`. Next, **Nested loops** nests
loops to build grids, and **Loop patterns** names the jobs loops do most. Then
Part 4's mini-projects, a [Number Guessing Game](project-03-number-guess.html)
and [Rock-Paper-Scissors](project-rock-paper-scissors.html), combine decisions
and repetition.
