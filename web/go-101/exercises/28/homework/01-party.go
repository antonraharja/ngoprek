// Homework 28, problem 1: A party of heroes.
//
// The hero struct and newHero are provided. Add:
//   line() string            -- a hero method that returns "<name> (<hp> HP)"
//   rollCall(party []hero)   -- a function that prints every hero, numbered
//                               from 1, as "1. Ada (100 HP)"
//
// Make a party of three heroes and call rollCall. Then add a fourth hero,
// Dan with 90 HP, to the slice, print "Dan joins the party.", and call
// rollCall again.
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

// TODO: define line and rollCall here, outside main.

func main() {
	// TODO: write your code here, in place of this placeholder line:
	fmt.Println("TODO: replace this line", newHero("Ada", 100))
}
