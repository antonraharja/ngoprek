// Chapter 21a example: the Number Guessing Game with readGuess, the function
// the Part 1 mini-project imagined.
// Run with: go run exercises/21/10-read-guess.go

package main

import (
	"bufio"
	"fmt"
	"math/rand/v2"
	"os"
	"strconv"
	"strings"
)

var reader = bufio.NewReader(os.Stdin)

func readLine(prompt string) (string, error) {
	fmt.Print(prompt)
	text, err := reader.ReadString('\n')
	line := strings.TrimSpace(text)
	if err != nil && line == "" {
		return "", err
	}
	return line, nil
}

func readInt(prompt string) (int, error) {
	for {
		line, err := readLine(prompt)
		if err != nil {
			return 0, err
		}

		number, err := strconv.Atoi(line)
		if err == nil {
			return number, nil
		}
		fmt.Println("That is not a whole number.")
	}
}

func readGuess() (int, error) {
	return readInt("Guess: ")
}

func main() {
	target := rand.IntN(100) + 1
	attempts := 0

	fmt.Println("I am thinking of a number between 1 and 100.")

	for {
		guess, err := readGuess()
		if err != nil {
			fmt.Println("No more input. The number was", target)
			return
		}
		attempts++

		if guess < target {
			fmt.Println("Too low.")
		} else if guess > target {
			fmt.Println("Too high.")
		} else {
			fmt.Println("Correct! You got it in", attempts, "attempts.")
			break
		}
	}
}
