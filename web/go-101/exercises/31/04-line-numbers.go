// Chapter 31 example: reading a file one line at a time.
// Run with: go run exercises/31/04-line-numbers.go

package main

import (
	"bufio"
	"fmt"
	"os"
)

func printNumbered(name string) error {
	f, err := os.Open(name)
	if err != nil {
		return err
	}
	defer f.Close()

	scanner := bufio.NewScanner(f)
	number := 0
	for scanner.Scan() {
		number++
		fmt.Printf("%2d  %s\n", number, scanner.Text())
	}
	return scanner.Err()
}

func main() {
	err := printNumbered("exercises/31/poem.txt")
	if err != nil {
		fmt.Println("Error:", err)
	}
}
