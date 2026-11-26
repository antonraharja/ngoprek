// Chapter 35 example: time.Duration, an amount of time.
// Run with: go run exercises/35/05-durations.go

package main

import (
	"fmt"
	"time"
)

func main() {
	fmt.Println(90 * time.Minute)
	fmt.Println(1500 * time.Millisecond)

	d := 2*time.Hour + 15*time.Minute
	fmt.Println(d)
	fmt.Println(d.Minutes())
	fmt.Println(d.Hours())

	// A number in a variable must be turned into a Duration first.
	minutes := 45
	wait := time.Duration(minutes) * time.Minute
	fmt.Println(wait)

	// ParseDuration reads text such as "1h20m" or "90s".
	parsed, err := time.ParseDuration("1h20m")
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println(parsed, parsed.Minutes())

	_, err = time.ParseDuration("20 minutes")
	fmt.Println("Error:", err)
}
