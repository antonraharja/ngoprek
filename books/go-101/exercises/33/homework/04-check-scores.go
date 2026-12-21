// Homework 33a, challenge: A score file checker.
//
// usage: check FILE...
//
// Check each scores file, like exercises/33/scores.txt: one "name points" pair
// per line, where points is a whole number of 0 or more. Empty lines are fine.
//
//   - A good file prints "FILE: ok" to standard output.
//   - A bad file reports EVERY bad line, not just the first, as
//     "FILE:LINE: what is wrong". Collect them with errors.Join.
//   - A file that cannot be opened is one more problem, and the tool goes on
//     with the next file.
//
// All the problems go to standard error at the end. Exit codes:
//
//	0  every file is good
//	1  at least one problem
//	2  no FILE given
//
// Use the run pattern from the chapter: main only turns the error from run
// into a message and an exit code.
//
// Run with: go run exercises/33/homework/04-check-scores.go exercises/33/scores.txt exercises/33/homework/messy-scores.txt

package main

import "fmt"

func main() {
	// TODO: write the tool, in place of this line:
	fmt.Println("TODO: replace this line")
}
