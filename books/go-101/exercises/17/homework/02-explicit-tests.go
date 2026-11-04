// Homework 17, problem 2: Say what you mean.
//
// None of these variables can go in an if by itself except isReady.
// For each one, print the value and the result of the test that asks
// "is this different from its zero value?". Use %q for the strings.
// The output should be:
//   0 false
//   "" false
//   false false
//   "hi" true
//   1 true
//
// Run with: go run exercises/17/homework/02-explicit-tests.go

package main

import "fmt"

func main() {
	count := 0
	name := ""
	isReady := false
	greeting := "hi"
	level := 1

	// TODO: write your code here, in place of this placeholder line:
	fmt.Println("TODO: replace this line", count, name, isReady, greeting, level)
}
