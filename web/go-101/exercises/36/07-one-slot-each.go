// Chapter 36 example: each goroutine writes its answer into its own slot.
// Run with: go run exercises/36/07-one-slot-each.go

package main

import (
	"fmt"
	"sync"
	"time"
)

// slowSquare pretends that squaring a number takes a while.
func slowSquare(n int) int {
	time.Sleep(300 * time.Millisecond)
	return n * n
}

func main() {
	start := time.Now()

	numbers := []int{2, 3, 4, 5, 6}
	results := make([]int, len(numbers))

	var wg sync.WaitGroup
	for i, n := range numbers {
		wg.Go(func() {
			results[i] = slowSquare(n)
		})
	}
	wg.Wait()

	for i, n := range numbers {
		fmt.Printf("%d squared is %d\n", n, results[i])
	}
	fmt.Println("Took", time.Since(start).Round(100*time.Millisecond))
}
