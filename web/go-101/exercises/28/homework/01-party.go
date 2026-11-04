// Homework 28, problem 1: A party of heroes.
//
// The hero struct and newHero are provided. Make a slice of three heroes with
// different names and hit points, loop over it, and print each one's name and
// HP on its own line, as "<name>: <hp> HP".
//
// Run with: go run exercises/28/homework/01-party.go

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
