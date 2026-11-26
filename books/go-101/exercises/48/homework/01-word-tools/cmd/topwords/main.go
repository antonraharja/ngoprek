// Homework 48, problem 1: Word tools.
//
// This program does everything in package main. Change it so that:
//   - countWords and topWords move to internal/words, as Count and Top
//   - main only calls them and prints, as it does now
//   - a second program, cmd/longest, prints the longest word in the same text,
//     using a new function Longest in package words
// The text can move to package words too, as Sample, so that both programs
// use it.
//
// Run from the module folder:
//   cd exercises/48/homework/01-word-tools
//   go run ./cmd/topwords

package main

import (
	"fmt"
	"slices"
	"strings"
)

const text = "the quick cat sat on the mat and the dog sat on the cat"

// countWords counts how often each word appears, ignoring case.
func countWords(text string) map[string]int {
	counts := map[string]int{}
	for _, word := range strings.Fields(strings.ToLower(text)) {
		counts[word]++
	}
	return counts
}

// topWords returns the n most common words, most common first. Words with
// the same count are sorted A to Z.
func topWords(counts map[string]int, n int) []string {
	words := []string{}
	for word := range counts {
		words = append(words, word)
	}
	slices.SortFunc(words, func(a, b string) int {
		if counts[a] != counts[b] {
			return counts[b] - counts[a]
		}
		return strings.Compare(a, b)
	})
	if len(words) > n {
		words = words[:n]
	}
	return words
}

func main() {
	counts := countWords(text)
	for _, word := range topWords(counts, 3) {
		fmt.Printf("%-5s %d\n", word, counts[word])
	}
}
