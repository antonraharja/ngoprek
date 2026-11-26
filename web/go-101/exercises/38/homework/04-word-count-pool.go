// Homework 38, challenge: Counting words with a pool.
//
// Count every word in the documents below with a pool of three workers. Each
// worker takes a document from a jobs channel, splits it with strings.Fields,
// lowers each word with strings.ToLower, and adds it to one shared tally. The
// tally is a struct with a mutex and a map, as in the chapter. When every
// worker is done, print the five most common words, the most common first. Two
// words with the same count go in alphabetical order.
//
// Run with: go run exercises/38/homework/04-word-count-pool.go

package main

import "fmt"

// TODO: write the tally type, newTally, add, and snapshot.

// TODO: write the worker function.

func main() {
	documents := []string{
		"The cat sat on the mat",
		"The dog sat on the log",
		"A cat and a dog met on a mat",
		"The end",
		"The cat and the dog are friends now",
	}

	// TODO: start three workers, send them the documents, wait for them, and
	// print the five most common words like this:
	//   the   7
	fmt.Println("TODO: count", len(documents), "documents")
}
