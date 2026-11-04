// Homework 25, problem 1: main file. This file is finished. Work in
// greet/greet.go.
//
// Run from this folder:
//   cd exercises/25/homework/01-greet-module
//   go run .

package main

import "greetmodule/greet"

func main() {
	greet.Hello("Keiko")
	greet.Bye("Keiko")
}
