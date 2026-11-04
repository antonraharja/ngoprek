// Chapter 09 example: the same three values, two ways.

package main

import "fmt"

func main() {
	fmt.Println("Keiko", 7, 95)                   // commas: a space between each
	fmt.Println("Keiko" + " " + "7" + " " + "95") // glued with +, single spaces
}
