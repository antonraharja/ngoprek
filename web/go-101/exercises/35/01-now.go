// Chapter 35 example: the current date and time, and its parts.
// Run with: go run exercises/35/01-now.go

package main

import (
	"fmt"
	"time"
)

func main() {
	now := time.Now()
	fmt.Println(now)

	fmt.Println("Year:   ", now.Year())
	fmt.Println("Month:  ", now.Month())
	fmt.Println("Day:    ", now.Day())
	fmt.Println("Weekday:", now.Weekday())
	fmt.Printf("Time:    %02d:%02d\n", now.Hour(), now.Minute())
}
