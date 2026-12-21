// Homework 21a, problem 1: Yes or no.
//
// reader and readLine from the chapter are provided. Define
//   readYesNo(prompt string) (bool, error)
// It asks with the prompt until the answer is "y" or "n". "y" gives true and
// "n" gives false, both with a nil error. Any other answer prints
// "Please type y or n." and asks again. When the input runs out, it passes the
// error from readLine on to its caller.
//
// In main, ask "Save the game? (y/n) ". Print "Saved." or "Not saved.", or
// "No more input." if the input ran out.
//
// Run with: go run exercises/21/homework/05-yes-no.go

package main

import (
	"bufio"
	"fmt"
	"os"
	"strings"
)

var reader = bufio.NewReader(os.Stdin)

// readLine prints the prompt and gives back one trimmed line. The error is
// not nil when there is no more input.
func readLine(prompt string) (string, error) {
	fmt.Print(prompt)
	text, err := reader.ReadString('\n')
	line := strings.TrimSpace(text)
	if err != nil && line == "" {
		return "", err
	}
	return line, nil
}

// TODO: define readYesNo here, outside main.

func main() {
	// TODO: write your code here, in place of this placeholder line:
	fmt.Println("TODO: replace this line")
}
