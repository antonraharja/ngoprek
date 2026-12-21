# 26. Structs and methods — Homework solutions

The `.go` solution files are in `exercises/26/homework/solutions/`.

## Problem 1 — Rectangle

**Problem.** A `rectangle` with `area`, `perimeter`, `isSquare` and a
`show` method that uses the other three.

**How to think about it.** Each of the first three methods answers one question
about the fields and returns the answer. None of them changes the rectangle, so
value receivers fit. `show` is a method too, so inside it `r` is the
rectangle, and `r.area()` calls another method on the same value. That keeps
each formula in one place.

**Worked solution.**

```go
package main

import "fmt"

type rectangle struct {
	w int
	h int
}

func (r rectangle) area() int {
	return r.w * r.h
}

func (r rectangle) perimeter() int {
	return 2 * (r.w + r.h)
}

func (r rectangle) isSquare() bool {
	return r.w == r.h
}

func (r rectangle) show() {
	fmt.Printf("%dx%d: area %d, perimeter %d, square %v\n", r.w, r.h, r.area(), r.perimeter(), r.isSquare())
}

func main() {
	r1 := rectangle{w: 3, h: 4}
	r2 := rectangle{w: 5, h: 5}

	r1.show() // 3x4: area 12, perimeter 14, square false
	r2.show() // 5x5: area 25, perimeter 20, square true
}
```

Output:

    3x4: area 12, perimeter 14, square false
    5x5: area 25, perimeter 20, square true

**Common mistakes.**

- Writing `area()` with no `r.` inside `show`. A method is not a plain
  function, so Go stops with `undefined: area`. Call it on the receiver:
  `r.area()`.
- Writing `r.area` without the parentheses in the `Printf` arguments. That
  is the method itself, not its result, and `go vet` warns about it.

## Problem 2 — Dog with bark

**Problem.** Two dogs that bark with their own names, and a `greet` method
that takes another dog.

**How to think about it.** The receiver is the dog in front of the dot, and the
parameter is the other one. In `rex.greet(lassie)`, `d` is Rex and `other`
is Lassie, so the method reads one name from each.

**Worked solution.**

```go
package main

import "fmt"

type dog struct {
	name string
}

func (d dog) bark() {
	fmt.Printf("%s: Woof!\n", d.name)
}

func (d dog) greet(other dog) {
	fmt.Printf("%s sniffs %s.\n", d.name, other.name)
}

func main() {
	rex := dog{name: "Rex"}
	lassie := dog{name: "Lassie"}

	rex.bark()    // Rex: Woof!
	lassie.bark() // Lassie: Woof!

	rex.greet(lassie) // Rex sniffs Lassie.
	lassie.greet(rex) // Lassie sniffs Rex.
}
```

Output:

    Rex: Woof!
    Lassie: Woof!
    Rex sniffs Lassie.
    Lassie sniffs Rex.

**Common mistakes.**

- Writing `d.name` twice in `greet`. Then `rex.greet(lassie)` prints
  `Rex sniffs Rex.` The other dog's name is `other.name`.
- Using a variable `name` outside the functions instead of the fields. Both
  dogs would then print the same name.

## Problem 3 — Price tag

**Problem.** `label` describes an item, and `withDiscount` gives back a
cheaper copy while the original keeps its price.

**How to think about it.** A value receiver is a copy, and here that is what
you want. `withDiscount` lowers the price of its copy and returns it. The
caller keeps the result in a new variable, `sale`, so there are now two items.
The discount is `price * percent / 100`. Multiply first: `percent / 100` on
its own is `0` in whole numbers, as Chapter 13 showed.

**Worked solution.**

```go
package main

import "fmt"

type item struct {
	name  string
	price int
}

func (it item) label() string {
	return fmt.Sprintf("%s: %d gold", it.name, it.price)
}

func (it item) withDiscount(percent int) item {
	it.price = it.price - it.price*percent/100
	return it
}

func main() {
	sword := item{name: "sword", price: 50}
	sale := sword.withDiscount(20)

	fmt.Println(sword.label()) // sword: 50 gold
	fmt.Println(sale.label())  // sword: 40 gold
}
```

Output:

    sword: 50 gold
    sword: 40 gold

**Common mistakes.**

- Writing `it.price * (percent / 100)`. `20 / 100` is `0`, so nothing is
  taken off.
- Calling `sword.withDiscount(20)` on a line by itself and printing
  `sword.label()`. The result was dropped, and the sword still costs 50.

## Challenge — Room

**Problem.** A room that can list its exits in order and describe itself.

**How to think about it.** `exitNames` is the collect, sort and return
pattern from Chapter 23, with `r.exits` as the map. `describe` prints line by
line, and only prints the items when `len(r.items)` is above 0. It calls
`r.exitNames()` and joins the result. A value receiver is enough, because
nothing changes. A method can be called on a struct read straight out of a map,
as in `rooms[1].describe()`.

**Worked solution.**

```go
package main

import (
	"fmt"
	"slices"
	"strings"
)

type room struct {
	name        string
	description string
	exits       map[string]int
	items       []string
}

func (r room) exitNames() []string {
	names := []string{}
	for direction := range r.exits {
		names = append(names, direction)
	}
	slices.Sort(names)
	return names
}

func (r room) describe() {
	fmt.Printf("-- %s --\n", r.name)
	fmt.Println(r.description)
	if len(r.items) > 0 {
		fmt.Println("Items here: " + strings.Join(r.items, ", "))
	}
	fmt.Println("Exits: " + strings.Join(r.exitNames(), ", "))
}

func main() {
	rooms := map[int]room{
		1: {
			name:        "Forest Path",
			description: "You are on a moss covered forest path. Birdsong drifts on the air.",
			exits:       map[string]int{"north": 2},
		},
		2: {
			name:        "Clearing",
			description: "A small clearing of wildflowers.",
			exits:       map[string]int{"south": 1, "east": 3},
			items:       []string{"torch"},
		},
	}

	rooms[1].describe()
	rooms[2].describe()
}
```

Output:

    -- Forest Path --
    You are on a moss covered forest path. Birdsong drifts on the air.
    Exits: north
    -- Clearing --
    A small clearing of wildflowers.
    Items here: torch
    Exits: east, south

**Common mistakes.**

- Ranging over `r.exits` and printing as you go, without sorting. The order of
  `east` and `south` then changes from run to run.
- Printing `Items here:` with nothing after it for the Forest Path. Check
  `len(r.items) > 0` first.

## Done?

You can group data in a struct and give it methods that read it. A method that
changes the original needs more: with a value receiver, the change goes to a
copy. The next chapter, **Pointers**, lets a method change the original.
