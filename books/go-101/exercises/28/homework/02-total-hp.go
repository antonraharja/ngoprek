// Homework 28, problem 2: Total HP.
//
// The hero struct and newHero are provided, and so is a party in which Cara
// has lost 50 HP. In one loop, add up two totals: everyone's hp and everyone's
// maxHP. Then print the party's health, with the percentage as a whole
// number:
//   Party HP: <total hp> / <total maxHP>, <percent> percent
//
// Run with: go run exercises/28/homework/02-total-hp.go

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

	// TODO: write your code here, in place of this placeholder line:
	fmt.Println("TODO: replace this line", len(party))
}
