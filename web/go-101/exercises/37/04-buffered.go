// Chapter 37 example: a buffered channel holds values until they are received.
// Run with: go run exercises/37/04-buffered.go

package main

import "fmt"

func main() {
	messages := make(chan string, 3)

	messages <- "one"
	messages <- "two"
	messages <- "three"
	fmt.Println("Waiting in the channel:", len(messages))

	fmt.Println(<-messages)
	fmt.Println(<-messages)
	fmt.Println(<-messages)

	// Try this: send a fourth message before the receives, and run it.
	// Then make the buffer bigger.
}
