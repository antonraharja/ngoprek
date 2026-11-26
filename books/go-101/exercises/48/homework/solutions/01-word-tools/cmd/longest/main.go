// Homework 48, problem 1: Word tools, the second program. (solution)
//
// Run from the module folder:
//   cd exercises/48/homework/solutions/01-word-tools
//   go run ./cmd/longest

package main

import (
	"fmt"

	"wordtools/internal/words"
)

func main() {
	word := words.Longest(words.Sample)
	fmt.Printf("Longest word: %s (%d letters)\n", word, len(word))
}
