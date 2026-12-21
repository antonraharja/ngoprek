// Part 4 mini-project: Number Guessing Game -- finished version.
//
// Run with: go run projects/03-number-guess/finished.go

package main

import (
	"bufio"
	"fmt"
	"math/rand/v2"
	"os"
	"strconv"
	"strings"
)

func main() {
	reader := bufio.NewReader(os.Stdin)

	target := rand.IntN(100) + 1
	attempts := 0

	fmt.Println("I am thinking of a number between 1 and 100.")

	for {
		fmt.Print("Guess: ")
		text, _ := reader.ReadString('\n')
		guess, _ := strconv.Atoi(strings.TrimSpace(text))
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
