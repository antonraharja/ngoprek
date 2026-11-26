// Homework 37, problem 3: Fix the deadlock.
//
// This program compiles, but it crashes when you run it with
// "fatal error: all goroutines are asleep - deadlock!". Find out why, and
// fix it in two different ways:
//
//  1. Change only the line that makes the channel.
//  2. Keep that line as it is, and send the scores from a goroutine.
//
// Both fixes should print the three scores and "Total: 225".
//
// Run with: go run exercises/37/homework/03-fix-the-deadlock.go

package main

import "fmt"

func main() {
	scores := make(chan int)

	scores <- 70
	scores <- 80
	scores <- 75

	total := 0
	for range 3 {
		s := <-scores
		fmt.Println("Score:", s)
		total += s
	}
	fmt.Println("Total:", total)
}
