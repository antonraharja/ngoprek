// Homework 36, problem 2: Wait for them.
//
// This program starts three goroutines with the go keyword, but main does
// not wait, so the reports rarely appear. Change it so that main waits for
// all three reports, then prints "All reports in". Use a sync.WaitGroup.
// Do not use time.Sleep in main.
//
// Run with: go run exercises/36/homework/02-wait-for-them.go

package main

import (
	"fmt"
	"time"
)

func report(room string) {
	time.Sleep(200 * time.Millisecond)
	fmt.Println(room, "is clean")
}

func main() {
	// TODO: make main wait for these three goroutines.
	go report("Kitchen")
	go report("Bedroom")
	go report("Bathroom")

	fmt.Println("All reports in")
}
