// Chapter 38 example: the other way to share. One goroutine owns the map, and
// the others send it words over a channel. Only the owner ever touches the map,
// so it needs no mutex.
// Run with: go run exercises/38/05-owner.go

package main

import (
	"fmt"
	"slices"
	"strings"
	"sync"
)

// countWords is the owner. It reads words until the channel is closed, then
// sends the finished map on result.
func countWords(words <-chan string, result chan<- map[string]int) {
	counts := map[string]int{}
	for w := range words {
		counts[w] = counts[w] + 1
	}
	result <- counts
}

func main() {
	lines := []string{
		"the cat sat on the mat",
		"the dog sat on the log",
		"a cat and a dog",
	}

	words := make(chan string)
	result := make(chan map[string]int)
	go countWords(words, result)

	var wg sync.WaitGroup
	for _, line := range lines {
		wg.Go(func() {
			for _, w := range strings.Fields(line) {
				words <- w
			}
		})
	}
	wg.Wait()
	close(words)

	counts := <-result

	keys := []string{}
	for k := range counts {
		keys = append(keys, k)
	}
	slices.Sort(keys)
	for _, k := range keys {
		fmt.Printf("%-4s %d\n", k, counts[k])
	}
}
