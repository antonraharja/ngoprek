// Homework 31, problem 2: The longest line. Solution.
//
// Run with: go run exercises/31/homework/solutions/02-longest-line.go

package main

import (
	"bufio"
	"fmt"
	"os"
)

func longestLine(name string) (int, string, error) {
	f, err := os.Open(name)
	if err != nil {
		return 0, "", err
	}
	defer f.Close()

	scanner := bufio.NewScanner(f)
	number := 0
	bestNumber := 0
	best := ""
	for scanner.Scan() {
		number++
		line := scanner.Text()
		if len(line) > len(best) {
			bestNumber = number
			best = line
		}
	}

	err = scanner.Err()
	if err != nil {
		return 0, "", err
	}
	return bestNumber, best, nil
}

func main() {
	number, text, err := longestLine("exercises/31/poem.txt")
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Printf("Line %d is the longest (%d bytes):\n", number, len(text))
	fmt.Println(text)
}
