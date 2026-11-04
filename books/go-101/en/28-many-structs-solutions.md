# 28. Many structs together — Homework solutions

Solution files are in `exercises/28/homework/solutions/`. All four use the same
small `hero` struct and `newHero` function from the top of each starter.

## Problem 1 — A party of heroes

**Problem.** Build a slice of three heroes and print each one.

**How to think about it.** `newHero` returns a `hero`, so the literal holds
three calls. The loop only reads, so the copy from `range` is fine.

**Worked solution.**

```go
package main

import "fmt"

type hero struct {
	name  string
	hp    int
	maxHP int
}

func newHero(name string, hp int) hero {
	return hero{name: name, hp: hp, maxHP: hp}
}

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}

	for _, h := range party {
		fmt.Printf("%s: %d HP\n", h.name, h.hp)
	}
}
```

Output:

    Ada: 100 HP
    Ben: 80 HP
    Cara: 120 HP

## Problem 2 — Total HP

**Problem.** Add up everyone's HP.

**How to think about it.** The accumulate pattern from Chapter 20, reading a
*field* instead of a plain number. This loop only reads too.

**Worked solution.**

```go
package main

import "fmt"

type hero struct {
	name  string
	hp    int
	maxHP int
}

func newHero(name string, hp int) hero {
	return hero{name: name, hp: hp, maxHP: hp}
}

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}

	total := 0
	for _, h := range party {
		total = total + h.hp
	}
	fmt.Printf("Team HP: %d\n", total) // Team HP: 300
}
```

## Problem 3 — Who is hurt?

**Problem.** Print every hero whose `hp` is below their `maxHP`.

**How to think about it.** The damage goes through the position, `party[1].hp`,
because that changes the hero in the slice. The `if` then compares two fields of
the same hero.

**Worked solution.**

```go
package main

import "fmt"

type hero struct {
	name  string
	hp    int
	maxHP int
}

func newHero(name string, hp int) hero {
	return hero{name: name, hp: hp, maxHP: hp}
}

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}

	party[1].hp = 30 // Ben took some damage

	for _, h := range party {
		if h.hp < h.maxHP {
			fmt.Printf("%s is hurt.\n", h.name) // Ben is hurt.
		}
	}
}
```

**Common mistakes.**

- Dealing the damage inside `for _, h := range party` with `h.hp = 30`. That
  changes the copy. The hero in the slice is not hurt, and the program prints
  nothing.

## Challenge — Strongest hero

**Problem.** Find the hero with the most HP.

**How to think about it.** Accumulate a maximum: keep a variable for the best
hero so far, and replace it whenever a stronger one appears. Start it as the
first hero. `strongest` is a copy, which is fine, because you only read it.

**Worked solution.**

```go
package main

import "fmt"

type hero struct {
	name  string
	hp    int
	maxHP int
}

func newHero(name string, hp int) hero {
	return hero{name: name, hp: hp, maxHP: hp}
}

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}

	strongest := party[0]
	for _, h := range party {
		if h.hp > strongest.hp {
			strongest = h
		}
	}
	fmt.Printf("Strongest: %s\n", strongest.name) // Strongest: Cara
}
```

**Common mistakes.**

- Starting with `var strongest *hero` and reading `strongest.hp` on the first
  turn. The pointer is `nil`, so the program crashes with
  `invalid memory address or nil pointer dereference`. Start with the first
  hero, or check for `nil` on the first turn.
- Using `party[0]` on an empty party. It crashes with
  `index out of range [0] with length 0`. If the party can be empty, check
  `len(party)` first.

## Done?

You can now manage a whole collection of structs with loops you already know,
and you know where `range` hands you a copy. Next, **Composition and
interfaces** shows how to write shared behaviour once.
