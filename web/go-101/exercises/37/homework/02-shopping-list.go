// Homework 37, problem 2: Shopping list.
//
// Write the function sendItems. It sends each item of the list on out, one
// at a time, and closes out when the list is done. In main, start sendItems
// in a goroutine, then use for range to receive and print every item with
// its number ("1. rice", "2. eggs", ...), and finish with "That is all".
//
// Run with: go run exercises/37/homework/02-shopping-list.go

package main

import "fmt"

// TODO: write sendItems(items []string, out chan<- string) here.

func main() {
	items := []string{"rice", "eggs", "tea", "bananas"}

	// TODO: write your code here, in place of these placeholder lines:
	fmt.Println("TODO: print the", len(items), "items")
}
