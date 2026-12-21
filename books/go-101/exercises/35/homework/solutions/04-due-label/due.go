// Homework 35a, challenge: Due label. Solution.
//
// Run the tests from this folder:
//   cd exercises/35/homework/solutions/04-due-label
//   go test -v

package due

import (
	"fmt"
	"time"
)

// calendarDay keeps only the year, month and day of t, at midnight UTC. A day
// in UTC is always exactly 24 hours long.
func calendarDay(t time.Time) time.Time {
	return time.Date(t.Year(), t.Month(), t.Day(), 0, 0, 0, 0, time.UTC)
}

// Label describes a due date as seen from now. It counts calendar days, so the
// time of day does not matter:
//
//	same day          "due today"
//	the next day      "due tomorrow"
//	later             "due in 5 days"
//	the day before    "overdue by 1 day"
//	earlier           "overdue by 3 days"
func Label(due time.Time, now time.Time) string {
	days := int(calendarDay(due).Sub(calendarDay(now)).Hours() / 24)

	switch {
	case days == 0:
		return "due today"
	case days == 1:
		return "due tomorrow"
	case days > 1:
		return fmt.Sprintf("due in %d days", days)
	case days == -1:
		return "overdue by 1 day"
	default:
		return fmt.Sprintf("overdue by %d days", -days)
	}
}
