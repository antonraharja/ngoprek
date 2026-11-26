// Chapter 35 example: turning text into a time with Parse.
// Run with: go run exercises/35/04-parse.go

package main

import (
	"fmt"
	"time"
)

func main() {
	day, err := time.Parse("2006-01-02", "2025-08-17")
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println(day)
	fmt.Println(day.Weekday())

	clock, err := time.Parse("15:04", "07:45")
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println(clock.Hour(), clock.Minute())

	// Text that does not match the layout gives an error.
	_, err = time.Parse("2006-01-02", "17-08-2025")
	fmt.Println("Error:", err)

	_, err = time.Parse("2006-01-02", "2025-02-30")
	fmt.Println("Error:", err)
}
