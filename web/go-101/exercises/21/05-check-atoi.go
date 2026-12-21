// Chapter 21a example: check the error from strconv.Atoi, so that a real 0
// and bad text are no longer the same thing.
// Run with: go run exercises/21/05-check-atoi.go

package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	reader := bufio.NewReader(os.Stdin)

	fmt.Print("Enter a whole number: ")
	text, _ := reader.ReadString('\n')

	number, err := strconv.Atoi(strings.TrimSpace(text))
	if err != nil {
		fmt.Println("That is not a whole number.")
		fmt.Println("The error says:", err)
		return
	}

	fmt.Println("You typed the number", number)
}
