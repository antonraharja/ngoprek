// Homework 33, problem 2: Sentinel errors. Solution.
//
// Run with: go run exercises/33/homework/solutions/02-library.go

package main

import (
	"errors"
	"fmt"
)

var errNoSuchBook = errors.New("no such book")
var errAlreadyOut = errors.New("book is already out")

func borrow(library map[string]bool, title string) error {
	out, ok := library[title]
	if !ok {
		return fmt.Errorf("%w: %s", errNoSuchBook, title)
	}
	if out {
		return errAlreadyOut
	}
	library[title] = true
	return nil
}

func main() {
	library := map[string]bool{"Dune": false, "Emma": false, "Ulysses": true}

	for _, title := range []string{"Dune", "Dune", "Hamlet", "Ulysses"} {
		err := borrow(library, title)
		switch {
		case errors.Is(err, errNoSuchBook):
			fmt.Println("We do not have that one:", err)
		case errors.Is(err, errAlreadyOut):
			fmt.Printf("Sorry, %s is out. Try again next week.\n", title)
		case err != nil:
			fmt.Println("Error:", err)
		default:
			fmt.Printf("You borrowed %s.\n", title)
		}
	}
}
