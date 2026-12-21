// Homework 14, problem 3: Censor.
//
// Replace every copy of the banned word in message with as many * as the
// word has letters, then print the result. Build the stars with
// strings.Repeat and len(banned), so a different banned word still works.
// Use strings.ReplaceAll for the swap.
//
// You need the strings package.
// Write the code that uses it first. When you save, VS Code adds the
// import for you. An import added by hand before any code uses it is
// removed again when you save. The import block should end up as:
//   import (
//       "fmt"
//       "strings"
//   )
//
// Run with: go run exercises/14/homework/03-censor.go

package main

import "fmt"

func main() {
	message := "this level is darn hard and darn long"
	banned := "darn"

	// TODO: write your code here, in place of this placeholder line:
	fmt.Println("TODO: replace this line", message, banned)
}
