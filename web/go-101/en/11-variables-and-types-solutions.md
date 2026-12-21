# 11. Variables and types — Homework solutions

The `.go` solution files are in
`exercises/11/homework/solutions/`. The walkthroughs below explain the
thinking.

## Problem 1 — Player vitals

**Problem.** Declare four variables of the right types and print
each with a label.

**How to think about it.** Four declarations, four print lines. Match
types to values: a string for `name`, whole numbers for `level` and
`hitPoints`, a bool for `alive`. Each label is a plain string, passed as
the first argument to `fmt.Println`.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	name := "Keiko"
	level := 7
	hitPoints := 95
	alive := true

	fmt.Println("Name:", name)
	fmt.Println("Level:", level)
	fmt.Println("Hit points:", hitPoints)
	fmt.Println("Alive:", alive)
}
```

Output:

    Name: Keiko
    Level: 7
    Hit points: 95
    Alive: true

`fmt.Println` prints the bool `true` as the text `true`, so no extra step
is needed.

The `fmt.Printf` form also works:

```go
alive := true
fmt.Printf("Alive: %v\n", alive)
```

**Common mistakes.**

- Quoting `true` or `false`. The output looks the same, but `"true"` is now
  a string, not a bool, so it cannot be used later where Go needs a bool.
- Writing `True` or `False` with a capital. Go stops with
  `undefined: True` because `True` is not a name it knows.

## Problem 2 — Type checker

**Problem.** Print the type of five values with `%T`.

**How to think about it.** Five `fmt.Printf` calls, each with `"%T\n"`
and one value; no variable needed.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	fmt.Printf("%T\n", "world")
	fmt.Printf("%T\n", 42)
	fmt.Printf("%T\n", 3.14)
	fmt.Printf("%T\n", false)
	fmt.Printf("%T\n", 7.0)
}
```

Output:

    string
    int
    float64
    bool
    float64

`7.0` is a `float64` even though its value is whole, because it was written
with a decimal point.

**Common mistakes.**

- Forgetting the `\n`. `fmt.Printf` adds no new line, so the words run
  together as `stringintfloat64boolfloat64`.
- Using `%t` instead of `%T`. Capital letters matter here too. `%t` is a
  different marker, for printing a bool.

## Problem 3 — Rename and reassign

**Problem.** Rename three poorly named variables, print, reassign,
print again.

**How to think about it.** This is about reading code. The starter
values hint at each variable's meaning: `a := "Sword of Light"` is an
item name, so rename it `itemName`. Then reassign with `=` and print.

**Worked solution.** Given the starter lines:

```go
a := "Sword of Light"
b := 12
c := true
fmt.Println("TODO: replace this line", a, b, c)
```

A reasonable rewrite:

```go
package main

import "fmt"

func main() {
	itemName := "Sword of Light"
	itemLevel := 12
	isEquipped := true

	fmt.Println("Before:", itemName, itemLevel, isEquipped)

	itemName = "Shield of Ages"
	itemLevel = 5
	isEquipped = false

	fmt.Println("After: ", itemName, itemLevel, isEquipped)
}
```

Output:

    Before: Sword of Light 12 true
    After:  Shield of Ages 5 false

**Common mistakes.**

- Using `:=` for the second round of values. The names already exist, so
  Go stops with `no new variables on left side of :=`.
- Changing a variable to a value of another type, such as
  `itemLevel = "five"`. Its type was set when it was declared.
- Naming a variable after a keyword like `type` or `range`. Go stops with
  a `syntax error`, because those words have a special meaning.

## Challenge — The zero value mystery

**Problem.** Declare a string with no value, look at its value and type,
then assign a value and look again.

**How to think about it.** Declare with `var treasure string`. `:=` cannot
do this, because `:=` needs a value. Print with the markers `%s` and `%T`,
set `treasure = "Gold Coin"`, then print again. The brackets are part of
the text you print, and they make the empty string visible.

**Worked solution.**

```go
// A zero value is what a Go variable holds when you declare it without
// giving it a value. Every type has one: 0 for numbers, false for bool,
// and the empty string for string. So a variable always holds a real value
// of its type. The type stays the same for the whole program.

package main

import "fmt"

func main() {
	var treasure string
	fmt.Printf("Before assignment: [%s] %T\n", treasure, treasure)

	treasure = "Gold Coin"
	fmt.Printf("After assignment:  [%s] %T\n", treasure, treasure)
}
```

Output:

    Before assignment: [] string
    After assignment:  [Gold Coin] string

The value changed, and the type did not.

**Common mistakes.**

- Expecting nothing to print for the zero value of an int. The zero value
  is a real number, so `var score int` prints `0`.
- Thinking the empty string means "no value". `""` is a real string with
  no characters in it. Chapter 12 measures it: its length is `0`.

## Done?

Next — **Strings** — digs into the type you have used most. Then
numbers, working with text, keyboard input, and the Part 3 mini-project.
