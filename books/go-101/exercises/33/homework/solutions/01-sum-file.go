// Homework 33, problem 1: Errors that say where. Solution.
//
// Run with: go run exercises/33/homework/solutions/01-sum-file.go

package main

import (
	"bufio"
	"errors"
	"fmt"
	"os"
	"strconv"
	"strings"
)

func sumFile(name string) (int, error) {
	f, err := os.Open(name)
	if err != nil {
		return 0, err
	}
	defer f.Close()

	total := 0
	number := 0
	scanner := bufio.NewScanner(f)
	for scanner.Scan() {
		number++
		n, err := strconv.Atoi(strings.TrimSpace(scanner.Text()))
		if err != nil {
			return 0, fmt.Errorf("%s:%d: %w", name, number, err)
		}
		total += n
	}
	return total, scanner.Err()
}

func main() {
	for _, name := range []string{"exercises/33/homework/numbers.txt", "exercises/33/homework/bad-numbers.txt"} {
		total, err := sumFile(name)
		if err != nil {
			fmt.Println("Error:", err)
			if errors.Is(err, strconv.ErrSyntax) {
				fmt.Println("(a line is not a whole number)")
			}
			continue
		}
		fmt.Printf("%s: total %d\n", name, total)
	}
}
