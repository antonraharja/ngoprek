// Chapter 35 example: adding to dates, the time between them, and comparing.
// Run with: go run exercises/35/06-date-math.go

package main

import (
	"fmt"
	"time"
)

const layout = "2006-01-02 15:04"

func main() {
	start := time.Date(2025, time.August, 17, 9, 30, 0, 0, time.UTC)

	end := start.Add(90 * time.Minute)
	fmt.Println("Ends:      ", end.Format(layout))
	fmt.Println("Length:    ", end.Sub(start))
	fmt.Println("Before:    ", start.Add(-15*time.Minute).Format(layout))

	fmt.Println("Next week: ", start.AddDate(0, 0, 7).Format(layout))
	fmt.Println("Next month:", start.AddDate(0, 1, 0).Format(layout))
	fmt.Println("Yesterday: ", start.AddDate(0, 0, -1).Format(layout))

	newYear := time.Date(2026, time.January, 1, 9, 30, 0, 0, time.UTC)
	days := int(newYear.Sub(start).Hours() / 24)
	fmt.Println("Days to new year:", days)

	fmt.Println(start.Before(end))
	fmt.Println(start.After(end))
	fmt.Println(end.Equal(start.Add(time.Hour + 30*time.Minute)))
}
