// Chapter 36 example: wait for goroutines with a sync.WaitGroup.
// Run with: go run exercises/36/04-waitgroup.go

package main

import (
	"fmt"
	"sync"
)

func greet(name string) {
	fmt.Println("Hello,", name)
}

func main() {
	var wg sync.WaitGroup

	wg.Go(func() {
		greet("Ana")
	})
	wg.Go(func() {
		greet("Budi")
	})
	wg.Go(func() {
		greet("Citra")
	})

	wg.Wait()
	fmt.Println("All done")

	// Try this: run the program several times and watch the order of the
	// names. Then add a fourth greeting.
}
