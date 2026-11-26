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

	select {
	case name := <-a:
		return name
	case name := <-b:
		return name
	case name := <-c:
		return name
	case <-time.After(limit):
		return "none"
	}
}

func main() {
	fmt.Println("With 1s:", fastest(time.Second))
	fmt.Println("With 100ms:", fastest(100*time.Millisecond))
}
