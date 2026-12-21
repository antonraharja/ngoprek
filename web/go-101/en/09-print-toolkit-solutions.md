# 09. The print toolkit — Homework solutions

The `.go` solution files are in `exercises/09/homework/solutions/`.

## Problem 1 — A stat row

**Problem.** Print three values on one line, comma-separated.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	fmt.Println("Keiko", 7, 95)
}
```

There are spaces between the values.

Output:

    Keiko 7 95

**Common mistakes.**

- Quoting the numbers. `7` and `"7"` look alike but are different
  types; the problem wants numbers.

## Problem 2 — A polished line

**Problem.** Build one exact sentence with `fmt.Printf`.

**How to think about it.** Put the `%s` and `%d` markers at the right
positions, with the surrounding text (spaces, words) as literal characters
in the string. Then list the values in the same order as the markers.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	fmt.Printf("%s has %d HP at level %d\n", "Keiko", 95, 7)
}
```

Output:

    Keiko has 95 HP at level 7

**Common mistakes.**

- Forgetting spaces around the words, giving `Keikohas95HPatlevel7`. The
  spaces between the markers are part of the string — put them exactly
  where you want them.
- Forgetting the `\n`. The line prints, but whatever comes next in the
  terminal is stuck to the end of it.
- Using the wrong marker. `%d` needs a whole number. Go still compiles
  `fmt.Printf("%d\n", "Keiko")`, and it prints `%!d(string=Keiko)`.

## Problem 3 — Spaced out

**Problem.** Three lines, a blank line between each, five `fmt.Println`
calls.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	fmt.Println("Line one")
	fmt.Println()
	fmt.Println("Line two")
	fmt.Println()
	fmt.Println("Line three")
}
```

**Common mistakes.**

- Writing `fmt.Println(" ")` (a space) instead of `fmt.Println()`
  (nothing). Both look blank, but `fmt.Println()` says "empty line"
  plainly.

## Challenge — Receipt

**Problem.** Print a small receipt: item lines, a blank line, then a
total.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	fmt.Printf("%s: %d\n", "apple", 3)
	fmt.Printf("%s: %d\n", "bread", 2)
	fmt.Printf("%s: %d\n", "milk", 4)
	fmt.Println()
	fmt.Printf("Total: %d\n", 3+2+4)
}
```

Output:

    apple: 3
    bread: 2
    milk: 4

    Total: 9

**Common mistakes.**

- Typing the total as a literal `9` instead of computing it. A computed
  total shows what was added, and it is correct when you change the sum; a
  typed one won't be.

## Done?

You can now show values exactly how you want. The last chapter of this
part — **Reading error messages** — covers the text Go prints when
something breaks.
