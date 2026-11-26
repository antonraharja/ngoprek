// Homework 33, problem 1: Errors that say where.
//
// numbers.txt and bad-numbers.txt hold one whole number per line. Write
// sumFile, which returns the total of the numbers in a file. When a line is
// not a whole number, return the error from strconv.Atoi wrapped with %w, with
// the file name and the line number in front, like this:
//
//	exercises/33/homework/bad-numbers.txt:3: strconv.Atoi: parsing "thirty": invalid syntax
//
// main is finished. It checks with errors.Is that the error from strconv is
// still inside, which only works if you wrap with %w.
//
// You will need to add "bufio", "os" and "strings" to the imports.
//
// Run with: go run exercises/33/homework/01-sum-file.go

package main

import (
	"errors"
	"fmt"
	"strconv"
)

func sumFile(name string) (int, error) {
	// TODO: open the file, read it line by line, and add up the numbers.
	return 0, nil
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
