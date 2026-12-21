# 27. Pointers — Homework solutions

The `.go` solution files are in `exercises/27/homework/solutions/`.

## Problem 1 — Point with move

**Problem.** Walk a point toward another one step at a time, printing where it
is, until it gets there.

**How to think about it.** `move` changes the fields, so it needs a pointer
receiver, and `distance` gets one too, to match. The walk is a `for` with a
condition, from Chapter 18, and the condition calls a method:
`a.distance(b) > 0`. Every `a.move(1, 1)` changes `a`, so the next check sees
the new position, and the loop ends when `a` sits on `b`. A counter, `steps`,
goes up by one each round. `%.3f` prints the distance with three decimals.

**Worked solution.**

```go
package main

import (
	"fmt"
	"math"
)

type point struct {
	x float64
	y float64
}

func (p *point) distance(other point) float64 {
	dx := p.x - other.x
	dy := p.y - other.y
	return math.Sqrt(dx*dx + dy*dy)
}

func (p *point) move(dx float64, dy float64) {
	p.x = p.x + dx
	p.y = p.y + dy
}

func main() {
	a := point{x: 0, y: 0}
	b := point{x: 5, y: 5}

	steps := 0
	for a.distance(b) > 0 {
		a.move(1, 1)
		steps++
		fmt.Printf("step %d: (%v, %v), distance %.3f\n", steps, a.x, a.y, a.distance(b))
	}
	fmt.Printf("Reached b in %d steps.\n", steps)
}
```

Output:

    step 1: (1, 1), distance 5.657
    step 2: (2, 2), distance 4.243
    step 3: (3, 3), distance 2.828
    step 4: (4, 4), distance 1.414
    step 5: (5, 5), distance 0.000
    Reached b in 5 steps.

**Common mistakes.**

- Writing `func (p point) move(...)` with no `*`. It compiles, but the move
  changes a copy, `a` never gets closer, and the loop never ends. Stop it with
  Ctrl + C.
- Moving by a step that never lands on `b`, such as `(1, 2)`. The distance goes
  down, then up again, but is never exactly 0, so the loop runs forever. A walk
  with another target needs another stopping rule, such as `distance < 1`.
- Forgetting to add `"math"` to the imports. Go stops with `undefined: math`.

## Problem 2 — Character

**Problem.** Two characters, a method that lets one hurt the other, and a fight
that runs until one of them is down.

**How to think about it.** `attack` changes the target, not the attacker, so the
target comes in as a `*character`. `keiko` and `ogre` are already pointers,
because `newCharacter` returns one, so `keiko.attack(ogre, 25)` passes the ogre
itself. Inside, `target.takeDamage(amount)` reuses the rule that keeps `hp` at 0
or above. The fight is a `for` with the condition
`keiko.isAlive() && ogre.isAlive()`, and the `if` stops a beaten ogre from
hitting back in the same round.

**Worked solution.**

```go
package main

import "fmt"

type character struct {
	name  string
	hp    int
	maxHP int
}

func newCharacter(name string, hp int) *character {
	return &character{name: name, hp: hp, maxHP: hp}
}

func (c *character) takeDamage(amount int) {
	c.hp = c.hp - amount
	if c.hp < 0 {
		c.hp = 0
	}
}

func (c *character) heal(amount int) {
	c.hp = c.hp + amount
	if c.hp > c.maxHP {
		c.hp = c.maxHP
	}
}

func (c *character) isAlive() bool {
	return c.hp > 0
}

func (c *character) report() {
	fmt.Printf("%s: %d / %d HP (alive: %v)\n", c.name, c.hp, c.maxHP, c.isAlive())
}

func (c *character) attack(target *character, amount int) {
	fmt.Printf("%s hits %s for %d.\n", c.name, target.name, amount)
	target.takeDamage(amount)
}

func main() {
	keiko := newCharacter("Keiko", 100)
	ogre := newCharacter("Ogre", 60)

	for keiko.isAlive() && ogre.isAlive() {
		keiko.attack(ogre, 25)
		if ogre.isAlive() {
			ogre.attack(keiko, 15)
		}
	}

	keiko.report() // Keiko: 70 / 100 HP (alive: true)
	ogre.report()  // Ogre: 0 / 60 HP (alive: false)
}
```

Output:

    Keiko hits Ogre for 25.
    Ogre hits Keiko for 15.
    Keiko hits Ogre for 25.
    Ogre hits Keiko for 15.
    Keiko hits Ogre for 25.
    Keiko: 70 / 100 HP (alive: true)
    Ogre: 0 / 60 HP (alive: false)

**Common mistakes.**

- Writing `attack(target character, amount int)`, without the `*`. `ogre` and
  `keiko` are pointers, so Go stops at the call with
  `cannot use keiko (variable of type *character) as character value in argument to ogre.attack`.
  Writing `*ogre` and `*keiko` at the calls would compile, but then the method
  damages a copy, and the fight never ends. Keep the `*` in the parameter.
- Leaving out `if ogre.isAlive()`. The ogre at 0 HP still hits back once, and
  Keiko ends with 55 HP.

## Problem 3 — Stack

**Problem.** A stack of strings with `push`, `pop`, `peek` and `size`, where
`pop` and `peek` report an empty stack instead of crashing.

**How to think about it.** `push` and `pop` change `items`, so by rule 1 they
need pointer receivers, and by rule 2 `peek` and `size` get them too. The top is
the last item, at index `len(s.items) - 1`. To pop, keep that item, then cut it
off with `s.items[:last]`, which is everything before the last index. Check the
length first: with no items, `last` would be `-1`, and `s.items[-1]` stops the
program. The `bool` tells the caller whether there was an item at all.

**Worked solution.**

```go
package main

import "fmt"

type stack struct {
	items []string
}

func (s *stack) push(v string) {
	s.items = append(s.items, v)
}

func (s *stack) pop() (string, bool) {
	if len(s.items) == 0 {
		return "", false
	}
	last := len(s.items) - 1
	top := s.items[last]
	s.items = s.items[:last]
	return top, true
}

func (s *stack) peek() (string, bool) {
	if len(s.items) == 0 {
		return "", false
	}
	return s.items[len(s.items)-1], true
}

func (s *stack) size() int {
	return len(s.items)
}

func main() {
	s := stack{}
	s.push("a")
	s.push("b")
	s.push("c")

	fmt.Println("size:", s.size()) // size: 3
	top, _ := s.peek()
	fmt.Println("top:", top) // top: c

	v, _ := s.pop()
	fmt.Println("popped:", v) // popped: c
	v, _ = s.pop()
	fmt.Println("popped:", v) // popped: b

	for s.size() > 0 {
		v, _ := s.pop()
		fmt.Println("popped:", v) // popped: a
	}

	v, ok := s.pop()
	fmt.Printf("empty pop: %q %v\n", v, ok) // empty pop: "" false
}
```

Output:

    size: 3
    top: c
    popped: c
    popped: b
    popped: a
    empty pop: "" false

**Common mistakes.**

- Giving `push` a value receiver, `func (s stack) push(v string)`. It appends to
  a copy, and `s.size()` in `main` stays `0`.
- Writing `s.items[:last-1]`. The end of a slice range is not included, so
  `[:last]` already leaves out the top item; `last-1` removes two.
- Reading `s.items[len(s.items)-1]` before checking the length. On an empty
  stack that is index `-1`, and the program stops with `index out of range [-1]`.

## Challenge — Dog and friend

**Problem.** A dog whose friend is a pointer to another dog, or `nil`.

**How to think about it.** A `*dog` field means "leads to a dog, or to nothing".
`newDog` leaves it out, so it starts as `nil`. `describe` must check for `nil`
before reading `d.friend.name`.

**Worked solution.**

```go
package main

import "fmt"

type dog struct {
	name   string
	friend *dog
}

func newDog(name string) *dog {
	return &dog{name: name}
}

func (d *dog) describe() {
	if d.friend == nil {
		fmt.Printf("%s has no friend.\n", d.name)
		return
	}
	fmt.Printf("%s is friends with %s.\n", d.name, d.friend.name)
}

func main() {
	rex := newDog("Rex")
	lassie := newDog("Lassie")
	rex.describe()
	lassie.describe()

	rex.friend = lassie
	rex.describe()
	lassie.describe()

	rex.friend.name = "Lady"
	rex.describe()
	lassie.describe()
}
```

Output:

    Rex has no friend.
    Lassie has no friend.
    Rex is friends with Lassie.
    Lassie has no friend.
    Rex is friends with Lady.
    Lady has no friend.

The last two lines show the sharing. `rex.friend` and `lassie` lead to the same
dog, so changing the name through one shows through the other. A `dog` field in
place of the `*dog` would not even compile, with
`invalid recursive type: dog refers to itself`, because a dog would have to
contain a whole dog, which contains a whole dog, without end. A pointer has a
fixed size.

**Common mistakes.**

- Reading `d.friend.name` with no `nil` check. The first call to `describe`
  crashes with `invalid memory address or nil pointer dereference`.

## Done?

You can now change a value through a pointer, and choose a receiver for a
method. Next, **Many structs together** puts structs in slices and maps, where
the copy from Chapter 26 comes back as a trap.
