// Homework 28, problem 3: Who is hurt?
//
// The hero struct and newHero are provided. Add a takeDamage(amount int)
// method with a pointer receiver, which lowers hp by amount but never below 0.
//
// A trap goes off. damage holds what it does to each hero, in party order:
// position 0 of damage is for position 0 of party, and so on. In one loop
// over the positions, make each hero take its damage. Then loop again and
// print, for every hero whose hp is below maxHP:
//   "<name> is down." when hp is 0
//   "<name> is hurt: <hp> / <maxHP> HP" otherwise
//
// Run with: go run exercises/28/homework/03-who-is-hurt.go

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

// TODO: define takeDamage here, outside main.

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}
	damage := []int{0, 100, 30}

	// TODO: write your code here, in place of this placeholder line:
	fmt.Println("TODO: replace this line", len(party), len(damage))
}
