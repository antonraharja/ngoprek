package main

import (
	"fmt"
	"time"
)

// sumUpTo adds 1 + 2 + ... + n, slowly.
func sumUpTo(n int) int {
	time.Sleep(300 * time.Millisecond)
	sum := 0
	for i := 1; i <= n; i++ {
		sum += i
	}
	return sum
}

func main() {
	answers := make(chan int)

	go func() {
		answers <- sumUpTo(100)
	}()

	fmt.Println("Working on it...")
	answer := <-answers
	fmt.Println("The sum of 1 to 100 is", answer)
}
