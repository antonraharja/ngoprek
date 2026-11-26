// Homework 48, problem 1: Word tools. (solution)
//
// Run from the module folder:
//   cd exercises/48/homework/solutions/01-word-tools
//   go run ./cmd/topwords

package main

import (
	"fmt"

	"wordtools/internal/words"
)

func main() {
	counts := words.Count(words.Sample)
	for _, word := range words.Top(counts, 3) {
		fmt.Printf("%-5s %d\n", word, counts[word])
	}
}
