// Command hello prints today's date and how many days are left in the year.
package main

import (
	"fmt"
	"time"
)

func main() {
	today := time.Now()
	lastDay := time.Date(today.Year(), time.December, 31, 0, 0, 0, 0, today.Location())
	days := lastDay.YearDay() - today.YearDay()

	fmt.Println("Today is", today.Format("2006-01-02"))
	fmt.Println("Days left this year:", days)
}
