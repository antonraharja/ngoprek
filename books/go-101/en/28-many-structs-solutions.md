# 28. Many structs together — Homework solutions

Solution files are in `exercises/28/homework/solutions/`. All four use the same
small `hero` struct and `newHero` function from the top of each starter.

## Problem 1 — A party of heroes

**Problem.** A `line` method, a `rollCall` function that numbers the party, and a
party that grows by one.

**How to think about it.** `line` only reads, so a value receiver is fine, and it
returns its text with `fmt.Sprintf` instead of printing. `rollCall` takes the
slice as a parameter, so the same loop prints the party before and after Dan
joins. `range` gives the position as well as the hero. Positions start at 0, so
the number on screen is `i+1`. `append` returns the longer slice, which goes back
into `party`, as in Chapter 22.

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

func (h hero) line() string {
	return fmt.Sprintf("%s (%d HP)", h.name, h.hp)
}

func rollCall(party []hero) {
	for i, h := range party {
		fmt.Printf("%d. %s\n", i+1, h.line())
	}
}

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}
	rollCall(party)

	party = append(party, newHero("Dan", 90))
	fmt.Println("Dan joins the party.")
	rollCall(party)
}
```

Output:

    1. Ada (100 HP)
    2. Ben (80 HP)
    3. Cara (120 HP)
    Dan joins the party.
    1. Ada (100 HP)
    2. Ben (80 HP)
    3. Cara (120 HP)
    4. Dan (90 HP)

**Common mistakes.**

- Printing `i` instead of `i+1`. The list then starts at `0. Ada (100 HP)`.
- Writing `append(party, newHero("Dan", 90))` on a line by itself. Go stops with
  `append(party, newHero("Dan", 90)) (value of type []hero) is not used`. Assign
  it back: `party = append(...)`.

## Problem 2 — Total HP

**Problem.** Add up the party's HP and its maximum HP, and show how healthy it
is as a percentage.

**How to think about it.** The accumulate pattern from Chapter 20, with two
running totals in the same loop, each reading a different *field*. This loop
only reads, so the copy in `h` is fine. The percentage is
`total * 100 / totalMax`. Multiply first: with whole numbers, `250 / 300` is
`0`, as Chapter 13 showed.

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
	party[2].hp = 70 // Cara took 50 damage

	total := 0
	totalMax := 0
	for _, h := range party {
		total = total + h.hp
		totalMax = totalMax + h.maxHP
	}
	percent := total * 100 / totalMax
	fmt.Printf("Party HP: %d / %d, %d percent\n", total, totalMax, percent) // Party HP: 250 / 300, 83 percent
}
```

Output:

    Party HP: 250 / 300, 83 percent

**Common mistakes.**

- Writing `total / totalMax * 100`. The division comes first and gives `0`, so
  the line says `0 percent`.
- Adding `h.hp` to both totals, after copying the first line. The line then says
  `250 / 250, 100 percent`, and the hurt hero does not show.

## Problem 3 — Who is hurt?

**Problem.** A `takeDamage` method, a trap that hurts each hero by a different
amount, and a report of who is hurt or down.

**How to think about it.** `takeDamage` changes the hero, so it needs a pointer
receiver, and the never-below-0 rule is the one from the Chapter 27 character.
The two slices line up by position, so one index serves both: in
`for i := range party`, `party[i]` is the hero and `damage[i]` is its damage.
`party[i].takeDamage(...)` works on the hero in the slice, not on a copy. The
report only reads, so the second loop can use `for _, h := range party`. Check
for 0 first: a hero who is down is also below `maxHP`.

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

// takeDamage lowers hp by amount, but never below 0.
func (h *hero) takeDamage(amount int) {
	h.hp = h.hp - amount
	if h.hp < 0 {
		h.hp = 0
	}
}

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}
	damage := []int{0, 100, 30}

	for i := range party {
		party[i].takeDamage(damage[i])
	}

	for _, h := range party {
		if h.hp == 0 {
			fmt.Printf("%s is down.\n", h.name) // Ben is down.
		} else if h.hp < h.maxHP {
			fmt.Printf("%s is hurt: %d / %d HP\n", h.name, h.hp, h.maxHP) // Cara is hurt: 90 / 120 HP
		}
	}
}
```

Output:

    Ben is down.
    Cara is hurt: 90 / 120 HP

**Common mistakes.**

- Dealing the damage in `for _, h := range party` with `h.takeDamage(...)`. That
  changes the copy `h`. The heroes in the slice are not hurt, and the program
  prints nothing.
- Writing `else if` the other way round, with the `hp < maxHP` test first. Ben's
  0 is below 80 too, so he is reported as `Ben is hurt: 0 / 80 HP` and never as
  down.

## Challenge — Strongest hero

**Problem.** Find the hero with the most HP, and make that hero in the party take
a hit.

**How to think about it.** Accumulate a maximum, as before, but keep the
position of the best hero, `best`, instead of a copy of it. Start it at `0`, the
first hero. Comparing reads `party[best].hp`, so it always looks at the hero in
the slice. Once the loop ends, `party[best].takeDamage(50)` changes that hero.
The final loop only reads, so a copy in `h` is fine there.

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

// takeDamage lowers hp by amount, but never below 0.
func (h *hero) takeDamage(amount int) {
	h.hp = h.hp - amount
	if h.hp < 0 {
		h.hp = 0
	}
}

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}

	best := 0 // position of the strongest hero so far
	for i := range party {
		if party[i].hp > party[best].hp {
			best = i
		}
	}
	fmt.Printf("Strongest: %s\n", party[best].name) // Strongest: Cara

	party[best].takeDamage(50)

	for _, h := range party {
		fmt.Printf("%s: %d / %d HP\n", h.name, h.hp, h.maxHP)
	}
}
```

Output:

    Strongest: Cara
    Ada: 100 / 100 HP
    Ben: 80 / 80 HP
    Cara: 70 / 120 HP

**Common mistakes.**

- Keeping a copy, `strongest := party[0]` and `strongest = h` in the loop, then
  calling `strongest.takeDamage(50)`. The name is right, but the hit lands on the
  copy, and the last line still says `Cara: 120 / 120 HP`.
- Using `party[0]` on an empty party. It crashes with
  `index out of range [0] with length 0`. If the party can be empty, check
  `len(party)` first.

## Done?

You can now manage a whole collection of structs with loops you already know,
and you know where `range` hands you a copy. Next, **Composition and
interfaces** shows how to write shared behaviour once.
