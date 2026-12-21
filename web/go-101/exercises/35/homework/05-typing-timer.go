// Homework 35a, problem 2: Typing timer.
//
// Show the sentence below and ask the user to type it and press Enter.
// Measure how long that takes, then print:
//
//   Time: 8.3s
//   Speed: 5.2 characters per second
//
// and on a third line "Perfect!" if the typed text is the same as the
// sentence, or "Not quite the same." if it is not.
//
// Round the time to a tenth of a second (100 * time.Millisecond). For the
// speed, divide the number of characters in the sentence by the time in
// seconds: a Duration has a Seconds method, like Minutes and Hours.
//
// You need more packages.
// Write the code that uses them first. When you save, VS Code adds the
// imports for you. An import added by hand before any code uses it is
// removed again when you save. The import block should end up as:
//   import (
//       "bufio"
//       "fmt"
//       "os"
//       "strings"
//       "time"
//   )
//
// Run with: go run exercises/35/homework/05-typing-timer.go

package main

import "fmt"

const sentence = "The quick brown fox jumps over the lazy dog"

func main() {
	// TODO: show the sentence, time the typing, and print the three lines,
	// in place of this placeholder line:
	fmt.Println("TODO: type", sentence)
}
