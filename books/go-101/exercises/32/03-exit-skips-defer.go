// Chapter 32 example: os.Exit ends the program at once, and skips deferred calls.
// Run with: go run exercises/32/03-exit-skips-defer.go

package main

import (
	"fmt"
	"os"
)

func main() {
	defer fmt.Println("This line never prints")

	fmt.Println("Stopping with exit code 3")
	os.Exit(3)
}
