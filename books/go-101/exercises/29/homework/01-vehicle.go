// Homework 29, problem 1: Vehicle and Car.
//
// The vehicle and car structs are provided. car embeds vehicle and has no
// methods of its own. vehicle has a km field and a describe method.
//
// Give vehicle a drive(km int) method that adds km to its km field. It must
// change the vehicle, so give it a pointer receiver (Chapter 27). describe
// already has one, following the rule from that chapter.
//
// In main, make a car named Beetle and call describe. Drive it 120 km, then
// 30 km, all through the car: beetle.drive(...). Call describe again, and
// print beetle.km.
//
// Run with: go run exercises/29/homework/01-vehicle.go

package main

import "fmt"

type vehicle struct {
	name string
	km   int
}

func (v *vehicle) describe() {
	fmt.Printf("%s has driven %d km.\n", v.name, v.km)
}

type car struct {
	vehicle
}

// TODO: define drive here, outside main.

func main() {
	// TODO: write your code here, in place of this placeholder line:
	fmt.Println("TODO: replace this line")
}
