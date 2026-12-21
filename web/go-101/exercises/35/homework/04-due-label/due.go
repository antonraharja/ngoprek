// Homework 35a, challenge: Due label.
//
// Write Label so that the tests in due_test.go pass, then add more rows to the
// table there.
//
// Run the tests from this folder:
//   cd exercises/35/homework/04-due-label
//   go test -v

package due

import "time"

// Label describes a due date as seen from now. It counts calendar days, so the
// time of day does not matter:
//
//	same day          "due today"
//	the next day      "due tomorrow"
//	later             "due in 5 days"
//	the day before    "overdue by 1 day"
//	earlier           "overdue by 3 days"
func Label(due time.Time, now time.Time) string {
	// TODO: count the calendar days from now to due, and pick the label.
	return "TODO"
}
