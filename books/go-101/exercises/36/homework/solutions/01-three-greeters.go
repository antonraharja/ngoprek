package main

import (
	"fmt"
	"sync"
)

func sayHello(n int) {
	fmt.Println("Hello from goroutine", n)
}

func main() {
	var wg sync.WaitGroup
	for n := 1; n <= 3; n++ {
		wg.Go(func() {
			sayHello(n)
		})
	}
	wg.Wait()
	fmt.Println("All greeters finished")
}
