// Homework 29, problem 2: Replace the method.
//
// The vehicle and car structs are provided. vehicle has a describe method,
// and an intro method that prints "Here comes <name>." and then calls
// v.describe(). car embeds vehicle and adds a doors field.
//
// Give car its own describe, which prints "<name> is a car with <doors> doors.".
//
// In main, make a vehicle named Cart and a car named Beetle with 2 doors.
// Call describe on both, then intro on both. Before you run it, write down
// what you expect beetle.intro() to print. Then run it, and add a comment in
// main that says why the last line reads as it does.
//
// Run with: go run exercises/29/homework/02-override.go

package main

import "fmt"

type vehicle struct {
	name string
}

func (v vehicle) describe() {
	fmt.Printf("%s is a vehicle.\n", v.name)
}

func (v vehicle) intro() {
	fmt.Printf("Here comes %s.\n", v.name)
	v.describe()
}

type car struct {
	vehicle
	doors int
}

// TODO: define car's own describe method here, outside main.

func main() {
	// TODO: write your code here, in place of this placeholder line:
	fmt.Println("TODO: replace this line")
}
