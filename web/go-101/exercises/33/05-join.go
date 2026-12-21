// Chapter 33a example: reporting every problem at once with errors.Join.
// Run with: go run exercises/33/05-join.go

package main

import (
	"errors"
	"fmt"
)

var errTooLong = errors.New("name is too long")

// checkPlayer returns every problem with a new player, or nil if there are none.
func checkPlayer(name string, points int) error {
	var problems []error
	if name == "" {
		problems = append(problems, errors.New("name is empty"))
	}
	if len(name) > 10 {
		problems = append(problems, fmt.Errorf("%w: %q has %d letters, the most is 10", errTooLong, name, len(name)))
	}
	if points < 0 {
		problems = append(problems, fmt.Errorf("points %d is below 0", points))
	}
	return errors.Join(problems...)
}

func main() {
	fmt.Println("Keiko, 12:", checkPlayer("Keiko", 12))

	err := checkPlayer("Bartholomew", -5)
	fmt.Println("Bartholomew, -5:")
	fmt.Println(err)
	fmt.Println("Too long?", errors.Is(err, errTooLong))
}
