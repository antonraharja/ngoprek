// Chapter 37 example: close the results channel once every worker is done.
// Run with: go run exercises/37/07-wait-then-close.go

package main

import (
	"fmt"
	"sync"
	"time"
)

// isPrime is slow on purpose, to stand in for real work.
func isPrime(n int) bool {
	time.Sleep(100 * time.Millisecond)
	if n < 2 {
		return false
	}
	for d := 2; d*d <= n; d++ {
		if n%d == 0 {
			return false
		}
	}
	return true
}

func main() {
	primes := make(chan int)

	var wg sync.WaitGroup
	for n := 1; n <= 20; n++ {
		wg.Go(func() {
			if isPrime(n) {
				primes <- n
			}
		})
	}

	go func() {
		wg.Wait()
		close(primes)
	}()

	count := 0
	for p := range primes {
		fmt.Print(p, " ")
		count++
	}
	fmt.Println()
	fmt.Println(count, "primes up to 20")
}
