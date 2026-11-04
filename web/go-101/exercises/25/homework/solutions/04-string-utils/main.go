package main

import (
	"fmt"

	su "stringmodule/stringutils"
)

func main() {
	fmt.Println(su.Shout("hello"))                     // HELLO!
	fmt.Println(su.Echo("hi", 4))                      // hi hi hi hi
	fmt.Println(su.ReverseWords("one two three four")) // four three two one
}
