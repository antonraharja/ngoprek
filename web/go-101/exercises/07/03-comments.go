// Chapter 07 example: comments.
// A single-line comment starts with two slashes.

package main

import "fmt"

func main() {
	fmt.Println("This line runs.") // This bit of the line is a comment.

	// This is a multi-line note written as several single-line comments.
	// Use // at the start of each line you want to comment out.
	// Useful for long notes or for temporarily disabling code.
	// Chapter 08 shows the other comment form, /* and */.

	fmt.Println("This line also runs.")
}
