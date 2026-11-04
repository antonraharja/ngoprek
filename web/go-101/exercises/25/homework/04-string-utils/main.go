// Homework 25, challenge: main file. Work in stringutils/stringutils.go. If
// you write different functions, change these calls to match.
//
// Run from this folder:
//   cd exercises/25/homework/04-string-utils
//   go run .

package main

import (
	"fmt"

	su "stringmodule/stringutils"
)

func main() {
	fmt.Println(su.Shout("hello"))
	fmt.Println(su.Echo("hi", 4))
	fmt.Println(su.ReverseWords("one two three four"))
}
