// Homework 25, problem 3: main file. This file is finished. Work in
// counter/counter.go.
//
// Run from this folder:
//   cd exercises/25/homework/03-counter
//   go run .

package main

import (
	"fmt"

	"countermodule/counter"
)

func main() {
	counter.Increment()
	counter.Increment()
	counter.Increment()
	fmt.Println(counter.Get()) // expect 3

	counter.Reset()
	fmt.Println(counter.Get()) // expect 0
}
