// Chapter 35a example: a program that passes the current time in.
//
// Run from this folder:
//   cd exercises/35/10-greeting
//   go run .
//   go test ./...

package main

import (
	"fmt"
	"time"

	"greetingapp/greeting"
)

func main() {
	fmt.Println(greeting.For(time.Now()))
}
