// Chapter 38 example: two goroutines write to one map with no protection. Go
// notices, and stops the whole program.
// Run with: go run exercises/38/03-map-crash.go

package main

import (
	"fmt"
	"sync"
)

func main() {
	counts := map[string]int{}

	var wg sync.WaitGroup
	for range 2 {
		wg.Go(func() {
			for range 100000 {
				counts["apple"] = counts["apple"] + 1
			}
		})
	}
	wg.Wait()

	fmt.Println(counts["apple"])
}
