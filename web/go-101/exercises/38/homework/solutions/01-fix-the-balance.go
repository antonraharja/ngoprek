package main

import (
	"fmt"
	"sync"
)

func main() {
	// mu protects balance.
	var mu sync.Mutex
	balance := 1000

	var wg sync.WaitGroup
	for range 4 {
		wg.Go(func() {
			for range 100000 {
				mu.Lock()
				balance = balance + 1
				mu.Unlock()
			}
		})
		wg.Go(func() {
			for range 100000 {
				mu.Lock()
				balance = balance - 1
				mu.Unlock()
			}
		})
	}
	wg.Wait()

	fmt.Println("Balance:", balance)
}
