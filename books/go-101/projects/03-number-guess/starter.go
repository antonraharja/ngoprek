// Part 4 mini-project: Number Guessing Game -- starter.
//
// Finish this file so it plays a game of "guess the number".
// See the chapter page (project-03-number-guess.html) for the full spec.
//
// As it is, the file reads one guess and prints one placeholder line.
// When you pick the target and convert the guess, add "math/rand" and
// "strconv" to the import list.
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

	// TODO: pick a random target from 1 to 100. Call rand.Intn once,
	// here, before the loop.

	// TODO: declare an attempts counter, starting at 0.

	fmt.Println("I am thinking of a number between 1 and 100.")

	// TODO: write a bare for loop around the lines below, so that it:
	//   1. prompts for a guess and reads it (done for you below),
	//   2. converts the guess with strconv.Atoi,
	//   3. adds 1 to attempts,
	//   4. uses if, else if, else to print "Too low.", "Too high.", or
	//      "Correct! You got it in N attempts.",
	//   5. leaves with break when the guess equals the target.
	fmt.Print("Guess: ")
	text, _ := reader.ReadString('\n')
	guess := strings.TrimSpace(text)

	// Replace this placeholder line:
	fmt.Println("TODO: replace this line", guess)
}
