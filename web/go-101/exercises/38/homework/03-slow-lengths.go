// Homework 38, problem 3: A pool of four.
//
// measure pretends to be slow: it takes 200 milliseconds to count the letters
// in a word. Ten words, one after another, take two seconds. Use a worker pool
// of four workers to measure all ten, then print each word with its length in
// the original order, and how long it took (about 600ms).
//
// Hint: send each job with its index in the slice, send the index back with the
// result, and store the result at that index.
//
// Run with: go run exercises/38/homework/03-slow-lengths.go

package main

import (
	"fmt"
	"time"
	"unicode/utf8"
)

// measure returns the number of letters in word, slowly.
func measure(word string) int {
	time.Sleep(200 * time.Millisecond)
	return utf8.RuneCountInString(word)
}

func main() {
	words := []string{
		"goroutine", "channel", "mutex", "worker", "pool",
		"select", "context", "deadline", "ticker", "signal",
	}
	lengths := make([]int, len(words))

	start := time.Now()

	// TODO: replace this loop with a worker pool of four workers.
	for i, w := range words {
		lengths[i] = measure(w)
	}

	for i, w := range words {
		fmt.Printf("%-10s %d\n", w, lengths[i])
	}
	fmt.Println("Took about", time.Since(start).Round(100*time.Millisecond))
}
