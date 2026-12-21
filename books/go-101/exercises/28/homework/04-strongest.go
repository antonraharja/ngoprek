// Homework 28, challenge: Strongest hero.
//
// The hero struct, newHero and takeDamage are provided. The strongest hero
// steps in front of the party and takes a 50 HP hit for everyone.
//
// Find the hero with the most HP and print "Strongest: <name>". Then make
// that hero, the one in the party slice, take 50 damage. Finally print every
// hero as "<name>: <hp> / <maxHP> HP", to check that the hit landed on the
// hero in the slice and not on a copy.
//
// Hint: remember the position of the best hero so far, not the hero itself.
//
// Run with: go run exercises/28/homework/04-strongest.go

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

	// TODO: write your code here, in place of this placeholder line:
	fmt.Println("TODO: replace this line", len(party))
}
