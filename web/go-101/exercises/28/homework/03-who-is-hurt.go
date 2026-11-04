// Homework 28, problem 3: Who is hurt?
//
// The hero struct and newHero are provided. Make a party, lower one hero's hp
// by assigning to it through the slice position, then loop over the party and
// print "<name> is hurt." for every hero whose hp is below maxHP.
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

func main() {
	// TODO: write your code here, in place of this placeholder line:
	fmt.Println("TODO: replace this line", newHero("Ada", 100))
}
