// Chapter 07 example: fmt.Println can take more than one argument.
// It puts a space between arguments.

package main

import "fmt"

func main() {
	fmt.Println("Hello,", "world!")

	// To control the spacing yourself, join the strings with +.
	fmt.Println("Hello, " + "world!")
}
