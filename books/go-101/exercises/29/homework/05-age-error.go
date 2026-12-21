// Homework 29a, problem 1: Age error.
//
// Define an ageError struct with an age field, both an int, and give it an
// Error() string method:
//   "age <age> is below 0"     when age is below 0
//   "age <age> is above 150"   otherwise
//
// Define checkAge(age int) error, which returns an ageError when age is below
// 0 or above 150, and nil otherwise.
//
// In main, check 30, -3 and 200. For each one, print "<age>: OK" or
// "<age>: <the error>".
//
// Run with: go run exercises/29/homework/05-age-error.go

package main

import "fmt"

// TODO: define ageError, its Error method and checkAge here, outside main.

func main() {
	// TODO: write your code here, in place of this placeholder line:
	fmt.Println("TODO: replace this line")
}
