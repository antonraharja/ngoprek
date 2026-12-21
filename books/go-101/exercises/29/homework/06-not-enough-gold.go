// Homework 29a, problem 2: Not enough gold.
//
// The goldError type is provided. Its need field says how much gold is
// missing. Define
//   buy(gold int, price int) (int, error)
// It returns the gold left after paying, with a nil error. If gold is less
// than price, it returns gold unchanged and a goldError whose need is
// price minus gold.
//
// In main, try to buy a 50 gold sword, first with 30 gold, then with 80 gold.
// On success print "Bought. <gold> gold left.". On an error, ask the error for
// its real type with a type assertion, and print "You need <need> more gold.".
//
// Run with: go run exercises/29/homework/06-not-enough-gold.go

package main

import "fmt"

type goldError struct {
	need int
}

func (e goldError) Error() string {
	return "not enough gold"
}

// TODO: define buy here, outside main.

func main() {
	// TODO: write your code here, in place of this placeholder line:
	fmt.Println("TODO: replace this line", goldError{need: 1})
}
