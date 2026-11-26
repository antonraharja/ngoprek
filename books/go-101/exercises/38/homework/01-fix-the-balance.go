// Homework 38, problem 1: Fix the balance.
//
// Four goroutines each pay in 1, a hundred thousand times. Four more each take
// out 1, a hundred thousand times. The balance should end where it started, at
// 1000. Run it as it is: it does not. Protect balance with a sync.Mutex, so
// that it prints 1000 every time.
//
// Run with: go run exercises/38/homework/01-fix-the-balance.go

package main

import (
	"fmt"
	"sync"
)

func main() {
	// TODO: add a mutex here, with a comment that says what it protects.
	balance := 1000

	var wg sync.WaitGroup
	for range 4 {
		wg.Go(func() {
			for range 100000 {
				// TODO: hold the lock while you change balance.
				balance = balance + 1
			}
		})
		wg.Go(func() {
			for range 100000 {
				// TODO: and here.
				balance = balance - 1
			}
		})
	}
	wg.Wait()

	fmt.Println("Balance:", balance)
}
