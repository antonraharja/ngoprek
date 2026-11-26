// Chapter 37 example: on an unbuffered channel, a send waits for a receiver.
// Run with: go run exercises/37/02-send-waits.go

package main

import (
	"fmt"
	"sync"
	"time"
)

func main() {
	start := time.Now()
	messages := make(chan string)

	var wg sync.WaitGroup
	wg.Go(func() {
		fmt.Println("Sender: sending")
		messages <- "hello"
		fmt.Println("Sender: sent, after", time.Since(start).Round(100*time.Millisecond))
	})

	time.Sleep(time.Second)
	fmt.Println("Main: receiving")
	msg := <-messages
	fmt.Println("Main: got", msg)

	wg.Wait()
}
