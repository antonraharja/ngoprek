// Homework 35, problem 1: Date formats. Solution.
//
// Run with: go run exercises/35/homework/solutions/01-formats.go

package main

import (
	"fmt"
	"time"
)

func main() {
	t := time.Date(2025, time.August, 17, 14, 5, 0, 0, time.UTC)

	fmt.Println(t.Format("2006-01-02"))
	fmt.Println(t.Format("02/01/2006"))
	fmt.Println(t.Format("Monday, 2 January 2006"))
	fmt.Println(t.Format("15:04"))
	fmt.Println(t.Format("3:04 PM"))
}
