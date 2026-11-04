// Chapter 15 example: read a name and greet.
// Run with: go run exercises/15/01-read-name.go

package main

import (
	"bufio"
	"fmt"
	"os"
	"strings"
)

func main() {
	reader := bufio.NewReader(os.Stdin)

	fmt.Println("What is your name?")
	text, _ := reader.ReadString('\n')
	name := strings.TrimSpace(text)

	fmt.Println("Hello, " + name)
}
