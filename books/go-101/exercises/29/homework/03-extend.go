// Homework 29, problem 3: Extend String.
//
// The vehicle and car types are provided. car embeds vehicle and adds a
// seats field.
//
//  1. Give vehicle a String() string method that returns "<name>, a vehicle".
//     Print a vehicle and a car with fmt.Println. The car prints with the
//     vehicle's text, because String is promoted.
//  2. Give car its own String() string method. It returns the text of its
//     embedded vehicle's String, followed by " with <seats> seats".
//
// Print the bike and the beetle again with fmt.Println. Both lines should use
// their own text.
//
// Run with: go run exercises/29/homework/03-extend.go

package main

import "fmt"

type vehicle struct {
	name string
}

type car struct {
	vehicle
	seats int
}

// TODO: define the two String methods here, outside main.

func main() {
	bike := vehicle{name: "Bike"}
	beetle := car{vehicle: vehicle{name: "Beetle"}, seats: 4}

	// TODO: print bike and beetle with fmt.Println, in place of this
	// placeholder line:
	fmt.Println("TODO: replace this line", bike.name, beetle.seats)
}
