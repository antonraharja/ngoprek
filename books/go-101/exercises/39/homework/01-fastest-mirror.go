// Homework 39, problem 1: The fastest mirror.
//
// The same file can be downloaded from three mirrors. askMirror is finished: it
// returns a channel that gets the mirror's name after a delay. Write fastest,
// which asks all three at once and returns the name of the first to answer. If
// none answers within limit, it returns "none".
//
// Run with: go run exercises/39/homework/01-fastest-mirror.go

package main

import (
	"fmt"
	"time"
)

// askMirror sends name on the channel after delay. The channel has room for
// one value, so the goroutine can always finish.
func askMirror(name string, delay time.Duration) <-chan string {
	answer := make(chan string, 1)
	go func() {
		time.Sleep(delay)
		answer <- name
	}()
	return answer
}

// fastest asks the three mirrors, and waits at most limit.
func fastest(limit time.Duration) string {
	a := askMirror("mirror A", 400*time.Millisecond)
	b := askMirror("mirror B", 150*time.Millisecond)
	c := askMirror("mirror C", 900*time.Millisecond)

	// TODO: use select to return the first answer from a, b or c, or "none"
	// when time.After(limit) is ready first. Then remove the next line, which
	// only stops Go from complaining that a, b and c are not used.
	_, _, _ = a, b, c
	return "TODO"
}

func main() {
	fmt.Println("With 1s:", fastest(time.Second))
	fmt.Println("With 100ms:", fastest(100*time.Millisecond))
}
