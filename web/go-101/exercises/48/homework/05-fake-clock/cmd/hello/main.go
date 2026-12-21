// Homework 48a, problem 2: A clock you can set.
//
// The TODOs are in internal/greet/greet.go and internal/greet/greet_test.go.
// When greet takes a Clock, this main gives it the real one.
//
// Run from the module folder:
//   cd exercises/48/homework/05-fake-clock
//   go run ./cmd/hello -name Keiko
// Test with: go test ./...

package main

import (
	"flag"
	"fmt"

	"hello/internal/greet"
)

func main() {
	name := flag.String("name", "friend", "who to greet")
	flag.Parse()

	// TODO: make a Greeter with greet.New(systemClock{}), and call its
	// Greeting method. systemClock is below.
	fmt.Println(greet.Greeting(*name))
}

// TODO: give systemClock a method Now() time.Time that returns time.Now().
type systemClock struct{}
