// Chapter 29a example: a type switch on an error.
// Run with: go run exercises/29/08-type-switch.go

package main

import (
	"errors"
	"fmt"
)

type levelError struct {
	level int
}

func (e levelError) Error() string {
	return fmt.Sprintf("level %d is not from 1 to 99", e.level)
}

func checkLevel(level int) error {
	if level < 1 || level > 99 {
		return levelError{level: level}
	}
	return nil
}

func explain(err error) {
	switch e := err.(type) {
	case nil:
		fmt.Println("No error.")
	case levelError:
		fmt.Println("Bad level:", e.level)
	default:
		fmt.Println("Other error:", e)
	}
}

func main() {
	explain(checkLevel(7))                  // No error.
	explain(checkLevel(150))                // Bad level: 150
	explain(errors.New("the disk is full")) // Other error: the disk is full
}
