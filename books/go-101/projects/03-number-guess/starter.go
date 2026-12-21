// Part 4 mini-project: Number Guessing Game -- starter.
//
// Finish this file so it plays a game of "guess the number".
// See the chapter page (project-03-number-guess.html) for the full spec.
//
// As it is, the file reads one guess and prints one placeholder line.
// Picking the target needs "math/rand/v2", and converting the guess needs
// "strconv". Write the code that uses them first and save: VS Code adds
// the imports. An import added by hand before any code uses it is removed
// again when you save.
//
// Run with: go run projects/03-number-guess/starter.go

package main

import (
	"bufio"
	"fmt"
	"os"
	"strings"
)

func main() {
	reader := bufio.NewReader(os.Stdin)

	// TODO: pick a random target from 1 to 100. Call rand.IntN once,
	// here, before the loop.

	// TODO: declare an attempts counter, starting at 0.

	fmt.Println("I am thinking of a number between 1 and 100.")

	// TODO: write a bare for loop around the lines below, so that it:
	//   1. prompts for a guess and reads it (done for you below),
	//   2. converts answer into a whole number, guess, with strconv.Atoi,
	//   3. adds 1 to attempts,
	//   4. uses if, else if, else to print "Too low.", "Too high.", or
	//      "Correct! You got it in N attempts.",
	//   5. leaves with break when the guess equals the target.
	fmt.Print("Guess: ")
	text, _ := reader.ReadString('\n')
	answer := strings.TrimSpace(text)

	// Replace this placeholder line:
	fmt.Println("TODO: replace this line", answer)
}
