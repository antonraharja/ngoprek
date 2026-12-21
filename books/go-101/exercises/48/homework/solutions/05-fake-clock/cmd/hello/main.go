// Homework 48a, problem 2: A clock you can set. (solution)
//
// Run from the module folder:
//   cd exercises/48/homework/solutions/05-fake-clock
//   go run ./cmd/hello -name Keiko
// Test with: go test ./...

package main

import (
	"flag"
	"fmt"
	"time"

	"hello/internal/greet"
)

func main() {
	name := flag.String("name", "friend", "who to greet")
	flag.Parse()

	g := greet.New(systemClock{})
	fmt.Println(g.Greeting(*name))
}

// systemClock is the real clock: it satisfies greet.Clock.
type systemClock struct{}

func (c systemClock) Now() time.Time {
	return time.Now()
}
