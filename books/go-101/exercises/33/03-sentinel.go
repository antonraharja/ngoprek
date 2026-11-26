// Chapter 33 example: sentinel errors, and errors.Is to tell them apart.
// Run with: go run exercises/33/03-sentinel.go

package main

import (
	"errors"
	"fmt"
)

var errNoName = errors.New("no name given")
var errNotFound = errors.New("no such player")

// findScore returns the score of the named player.
func findScore(scores map[string]int, name string) (int, error) {
	if name == "" {
		return 0, errNoName
	}
	score, ok := scores[name]
	if !ok {
		return 0, fmt.Errorf("%w: %s", errNotFound, name)
	}
	return score, nil
}

func main() {
	scores := map[string]int{"Keiko": 12, "Arif": 9}

	for _, name := range []string{"Keiko", "Budi", ""} {
		score, err := findScore(scores, name)
		switch {
		case errors.Is(err, errNotFound):
			fmt.Println("Not on the board:", err)
		case errors.Is(err, errNoName):
			fmt.Println("Type a name first.")
		case err != nil:
			fmt.Println("Error:", err)
		default:
			fmt.Printf("%s has %d points.\n", name, score)
		}
	}
}
