package main

import "fmt"

func main() {
	// Fix 1: a buffer with room for all three scores.
	scores := make(chan int, 3)

	scores <- 70
	scores <- 80
	scores <- 75

	total := 0
	for range 3 {
		s := <-scores
		fmt.Println("Score:", s)
		total += s
	}
	fmt.Println("Total:", total)

	// Fix 2: an unbuffered channel, with the sends in a goroutine.
	scores2 := make(chan int)

	go func() {
		scores2 <- 70
		scores2 <- 80
		scores2 <- 75
	}()

	total = 0
	for range 3 {
		s := <-scores2
		fmt.Println("Score:", s)
		total += s
	}
	fmt.Println("Total:", total)
}
