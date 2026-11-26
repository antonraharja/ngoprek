// Homework 36, problem 1: Three greeters.
//
// sayHello is provided. In main, start three goroutines with a
// sync.WaitGroup and wg.Go, one for each of the numbers 1, 2 and 3, so that
// each prints "Hello from goroutine <n>". Wait for all three, then print
// "All greeters finished". Run it a few times and compare the order.
//
// Run with: go run exercises/36/homework/01-three-greeters.go

package main

import "fmt"

func sayHello(n int) {
	fmt.Println("Hello from goroutine", n)
}

func main() {
	// TODO: write your code here, in place of this placeholder line:
	fmt.Println("TODO: replace this line")
}
