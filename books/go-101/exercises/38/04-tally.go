// Chapter 38 example: a struct that keeps a map and the mutex that guards it.
// Code outside the struct never touches the map or the lock. It calls the
// methods, and the methods do the locking.
// Run with: go run exercises/38/04-tally.go

package main

import (
	"fmt"
	"maps"
	"slices"
	"strings"
	"sync"
)

// tally counts words. Make one with newTally. It is safe to use from many
// goroutines at once.
type tally struct {
	mu     sync.Mutex     // mu protects counts
	counts map[string]int // word -> how many times it was seen
}

func newTally() *tally {
	return &tally{counts: map[string]int{}}
}

// add counts one more of word.
func (t *tally) add(word string) {
	t.mu.Lock()
	defer t.mu.Unlock()

	t.counts[word] = t.counts[word] + 1
}

// count returns how many times word was seen.
func (t *tally) count(word string) int {
	t.mu.Lock()
	defer t.mu.Unlock()

	return t.counts[word]
}

// snapshot returns a copy of all the counts. The caller can use the copy for
// as long as it likes, without the lock.
func (t *tally) snapshot() map[string]int {
	t.mu.Lock()
	defer t.mu.Unlock()

	return maps.Clone(t.counts)
}

func main() {
	lines := []string{
		"the cat sat on the mat",
		"the dog sat on the log",
		"a cat and a dog",
	}

	words := newTally()

	var wg sync.WaitGroup
	for _, line := range lines {
		wg.Go(func() {
			for _, w := range strings.Fields(line) {
				words.add(w)
			}
		})
	}
	wg.Wait()

	fmt.Println("the:", words.count("the"))

	counts := words.snapshot()
	keys := []string{}
	for k := range counts {
		keys = append(keys, k)
	}
	slices.Sort(keys)
	for _, k := range keys {
		fmt.Printf("%-4s %d\n", k, counts[k])
	}
}
