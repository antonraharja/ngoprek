// Homework 31, problem 3: A run counter. Solution.
//
// Run with: go run exercises/31/homework/solutions/03-run-counter.go

package main

import (
	"bufio"
	"errors"
	"fmt"
	"os"
)

func countLines(name string) (int, error) {
	f, err := os.Open(name)
	if errors.Is(err, os.ErrNotExist) {
		return 0, nil
	}
	if err != nil {
		return 0, err
	}
	defer f.Close()

	scanner := bufio.NewScanner(f)
	count := 0
	for scanner.Scan() {
		count++
	}
	return count, scanner.Err()
}

func appendLine(name string, line string) error {
	f, err := os.OpenFile(name, os.O_APPEND|os.O_CREATE|os.O_WRONLY, 0644)
	if err != nil {
		return err
	}
	defer f.Close()

	_, err = fmt.Fprintln(f, line)
	if err != nil {
		return err
	}
	return f.Close()
}

func main() {
	count, err := countLines("runs.txt")
	if err != nil {
		fmt.Println("Error:", err)
		return
	}

	run := count + 1
	fmt.Printf("This is run %d.\n", run)

	err = appendLine("runs.txt", fmt.Sprintf("Run %d", run))
	if err != nil {
		fmt.Println("Error:", err)
	}
}
