// Chapter 37 example: a deadlock, on purpose. This program crashes.
// Run with: go run exercises/37/03-deadlock.go

package main

import "fmt"

func main() {
	messages := make(chan string)

	messages <- "hello" // nobody is receiving, so this waits forever
	fmt.Println(<-messages)
}
