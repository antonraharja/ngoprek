# 20. Loop patterns — Homework solutions

The `.go` solution files are in `exercises/20/homework/solutions/`.

## Problem 1 — Factorial

**Problem.** Multiply 1 through 5 together.

**How to think about it.** Accumulate, but with `*=` instead of `+=`. Start the
product at `1`. Start at `0` and the answer is `0`, since anything times zero is
zero.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	product := 1
	for i := 1; i <= 5; i++ {
		product *= i
	}
	fmt.Println(product)
}
```

Output:

    120

## Problem 2 — Count multiples

**Problem.** Count numbers from 1 to 50 that divide evenly by 7.

**How to think about it.** Count pattern: the test is `i%7 == 0`, and the tally
is `hits++`.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	hits := 0
	for i := 1; i <= 50; i++ {
		if i%7 == 0 {
			hits++
		}
	}
	fmt.Println(hits)
}
```

The count is of 7, 14, 21, 28, 35, 42 and 49.

Output:

    7

## Problem 3 — First big cube

**Problem.** Find the first number from 1 to 20 whose cube is over `limit`, or
say that there is none.

**How to think about it.** Search pattern. `first` starts at `-1`, a value that
can never be the answer, and the loop stops at the first match. The new part
is the end: the loop can finish without a match. After the loop, `first` tells
you which case happened. If it is still `-1`, nothing matched; otherwise it
holds the answer.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	limit := 1000

	first := -1
	for i := 1; i <= 20; i++ {
		if i*i*i > limit {
			first = i
			break
		}
	}

	if first == -1 {
		fmt.Println("No number up to 20 has a cube over", limit)
	} else {
		fmt.Println(first, "cubed is", first*first*first)
	}
}
```

With `limit := 1000`, 10 × 10 × 10 is exactly 1000, which is not *over* 1000,
so the answer is 11.

Output:

    11 cubed is 1331

With `limit := 10000`, 20 × 20 × 20 is only 8000, so the loop ends without a
match.

Output:

    No number up to 20 has a cube over 10000

**Common mistakes.**

- Printing `first` without checking it. With `limit := 10000` the program
  then prints `-1 cubed is -1`.
- Forgetting `break`, so the loop runs on and `first` lands on the last match,
  20, not the first.
- Writing `i*i*i >= limit`. With `limit := 1000` that stops at 10, whose cube
  is equal to the limit, not over it.

## Challenge — Largest even number

**Problem.** Read numbers until `done`, then print how many there were and the
largest even one.

**How to think about it.** Three patterns in one loop. The loop itself is the
sentinel pattern: read, check for `done`, then convert. Each number is
counted. The even ones go through "find a maximum": keep the largest seen so
far and replace it when a bigger one comes. The trap is the start value. If
`largestEven` starts at `0` and every even number is negative, the program
reports `0`, which nobody typed. So a flag, `foundEven`, says whether there is
a largest yet. The first even number is always taken; after that, only a
bigger one replaces it.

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

	count := 0
	largestEven := 0
	foundEven := false

	for {
		fmt.Print("Number, or done: ")
		text, _ := reader.ReadString('\n')
		answer := strings.TrimSpace(text)
		if answer == "done" {
			break
		}

		n, _ := strconv.Atoi(answer)
		count++

		if n%2 == 0 {
			if !foundEven || n > largestEven {
				largestEven = n
				foundEven = true
			}
		}
	}

	fmt.Println(count, "numbers entered")
	if foundEven {
		fmt.Println("Largest even:", largestEven)
	} else {
		fmt.Println("No even numbers.")
	}
}
```

This run types five numbers, then `done`.

Input:

```text
7
12
-4
30
18
done
```

Output:

    Number, or done: 7
    Number, or done: 12
    Number, or done: -4
    Number, or done: 30
    Number, or done: 18
    Number, or done: done
    5 numbers entered
    Largest even: 30

With only negative even numbers, such as `-4` and `-10`, it prints
`Largest even: -4`. With no even numbers at all it prints `No even numbers.`

**Common mistakes.**

- Starting `largestEven` at `0` with no flag. Negative even numbers are then
  never taken, and the program reports `Largest even: 0`.
- Writing `count++` before the `done` check. The word `done` is then
  counted too, and the program reports one number more than was typed.
- Writing `n%2 == 0 || n > largestEven` in one condition. An odd number that is
  bigger then replaces the largest even one.

## Done?

That ends the chapters of Part 4. You can branch with `if` and `switch`, reason
about truth with `&&`, `||`, and `!`, repeat with every form of `for`, nest loops
for grids, and pick the right loop pattern on sight. Part 4 has **two**
mini-projects to tie it together: the
[Number Guessing Game](project-03-number-guess.html) and
[Rock-Paper-Scissors](project-rock-paper-scissors.html).
