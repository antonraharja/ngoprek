// Homework 39a, problem 1: A download with a time limit.
//
// download pretends to fetch a file in 8 chunks of 300 milliseconds each, 2.4
// seconds in all. Add a -timeout flag (flag.Duration, default 1s). Make a
// context with that timeout, and change download so that it takes the context
// as its first parameter and stops when the context is done.
//
// When the download finishes, print "Download complete." When it is stopped,
// print "Download stopped: " and the error to stderr, and exit with code 1.
//
// Run with: go run exercises/39/homework/02-download.go
//      and: go run exercises/39/homework/02-download.go -timeout 3s

package main

import (
	"fmt"
	"time"
)

const chunks = 8

// download fetches the chunks one after another.
// TODO: give it a ctx parameter, and stop when ctx is done.
func download() error {
	for i := 1; i <= chunks; i++ {
		time.Sleep(300 * time.Millisecond)
		fmt.Printf("chunk %d of %d\n", i, chunks)
	}
	return nil
}

func main() {
	// TODO: add the -timeout flag, and make the context.
	err := download()
	if err != nil {
		fmt.Println("TODO: report the error", err)
	}
	fmt.Println("Download complete.")
}
