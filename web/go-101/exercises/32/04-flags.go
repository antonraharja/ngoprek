// Chapter 32 example: options with the flag package.
// Run with: go run exercises/32/04-flags.go -name Keiko -times 2 -shout

package main

import (
	"flag"
	"fmt"
	"strings"
)

func main() {
	name := flag.String("name", "World", "who to greet")
	times := flag.Int("times", 1, "how many times to greet")
	shout := flag.Bool("shout", false, "greet in capital letters")
	flag.Parse()

	greeting := fmt.Sprintf("Hello, %s!", *name)
	if *shout {
		greeting = strings.ToUpper(greeting)
	}

	for range *times {
		fmt.Println(greeting)
	}
}
