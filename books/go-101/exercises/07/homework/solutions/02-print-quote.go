// Homework 07, problem 2 -- solution.
//
// The trick: wrap the string in backticks on the outside so the
// double quotes inside the string do not confuse Go.

package main

import "fmt"

func main() {
	fmt.Println(`"The best way to predict the future is to invent it."`)
	fmt.Println("                                            - Alan Kay")
}
