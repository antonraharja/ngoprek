// Homework 28, challenge: Strongest hero.
//
// The hero struct and newHero are provided. Make a party, loop over it, and
// print "Strongest: <name>" for the hero with the most HP. Remember the best
// so far, and replace it when you find a stronger one.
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

func main() {
	// TODO: write your code here, in place of this placeholder line:
	fmt.Println("TODO: replace this line", newHero("Ada", 100))
}
