// Homework 35, problem 3: Days between. Solution.
//
// Run with: go run exercises/35/homework/solutions/03-days-between.go 2025-08-17 2025-12-25

package main

import (
	"fmt"
	"os"
	"time"
)

const layout = "2006-01-02"

// parseDate turns text into a date, with an error message for a person.
func parseDate(text string) (time.Time, error) {
	date, err := time.Parse(layout, text)
	if err != nil {
		return time.Time{}, fmt.Errorf("%q is not a date like 2025-08-17", text)
	}
	return date, nil
}

func main() {
	if len(os.Args) != 3 {
		fmt.Fprintln(os.Stderr, "usage: days-between FIRST-DATE SECOND-DATE")
		os.Exit(1)
	}

	first, err := parseDate(os.Args[1])
	if err != nil {
		fmt.Fprintln(os.Stderr, "days-between:", err)
		os.Exit(1)
	}
	second, err := parseDate(os.Args[2])
	if err != nil {
		fmt.Fprintln(os.Stderr, "days-between:", err)
		os.Exit(1)
	}

	if second.Before(first) {
		first, second = second, first
	}

	days := int(second.Sub(first).Hours() / 24)
	fmt.Printf("From %s %s to %s %s: %d days\n",
		first.Weekday(), first.Format(layout),
		second.Weekday(), second.Format(layout), days)
}
