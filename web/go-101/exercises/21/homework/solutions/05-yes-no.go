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

// readYesNo asks until the answer is y or n. The error is not nil when there
// is no more input.
func readYesNo(prompt string) (bool, error) {
	for {
		line, err := readLine(prompt)
		if err != nil {
			return false, err
		}
		if line == "y" {
			return true, nil
		}
		if line == "n" {
			return false, nil
		}
		fmt.Println("Please type y or n.")
	}
}

func main() {
	save, err := readYesNo("Save the game? (y/n) ")
	if err != nil {
		fmt.Println("No more input.")
		return
	}

	if save {
		fmt.Println("Saved.")
	} else {
		fmt.Println("Not saved.")
	}
}
