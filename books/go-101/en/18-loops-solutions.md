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

## Problem 2 — Any multiplication table

**Problem.** Read a number, then print its table from `n * 1` to `n * 12`.

**How to think about it.** Two jobs, in order. First read the number once,
with the reading lines from Chapter 15. Then loop: a three-part `for` from 1
to 12, where each round prints one line built from `n`, `i` and `n*i`. The
read goes before the loop, because the table needs only one number.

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

	fmt.Print("Which table? ")
	text, _ := reader.ReadString('\n')
	n, _ := strconv.Atoi(strings.TrimSpace(text))

	for i := 1; i <= 12; i++ {
		fmt.Printf("%d * %d = %d\n", n, i, n*i)
	}
}
```

This run types `9`.

Input:

```text
9
```

Output:

    Which table? 9
    9 * 1 = 9
    9 * 2 = 18
    9 * 3 = 27
    9 * 4 = 36
    9 * 5 = 45
    9 * 6 = 54
    9 * 7 = 63
    9 * 8 = 72
    9 * 9 = 81
    9 * 10 = 90
    9 * 11 = 99
    9 * 12 = 108

**Common mistakes.**

- Putting the read inside the loop. The program then asks for a number twelve
  times, once per line.
- Writing `i < 12`. That stops at 11 and misses the last line.
- Printing `7` in place of `n`. The table is then always the table of 7,
  whatever the user types.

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

The sum `1+2+...+14 = 105` is the first total over 100.

Output:

    Stopped at i = 14 with total = 105

**Common mistakes.**

- Writing `i++` *before* adding to `total`. That adds the *next* `i`, not the
  current one. Order them on purpose.
- Putting the `break` after `i++`. Then the printed `i` is `15`, one past the
  `14` that pushed the total over 100, and the task asks for the `14`.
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

This run types `10`.

Input:

```text
10
```

Output:

    Enter a positive whole number n: 10
    Sum from 1 to 10 is 55
    Formula gives 55

Both numbers are ints, so `/` is whole number division. Here that is safe,
because `n * (n + 1)` is always even. Typing text gives `0`, as Chapter 15
warned, and the loop does not run at all.

Input:

```text
abc
```

Output:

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
