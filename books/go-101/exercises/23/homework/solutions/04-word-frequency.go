package main

import (
	"fmt"
	"slices"
)

func main() {
	words := []string{"apple", "banana", "apple", "cherry", "apple", "banana"}

	counts := map[string]int{}
	for _, word := range words {
		counts[word]++
	}

	keys := []string{}
	for word := range counts {
		keys = append(keys, word)
	}
	slices.Sort(keys)

	for _, word := range keys {
		fmt.Println(word, counts[word])
	}
}
