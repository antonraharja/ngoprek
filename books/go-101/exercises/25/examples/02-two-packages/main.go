// Chapter 25 example: a program that imports a package of your own.
//
// Run from this folder:
//   cd exercises/25/examples/02-two-packages
//   go run .

package main

import "twopackages/greet"

func main() {
	greet.Hello("Keiko")
	greet.Bye("Keiko")
}
