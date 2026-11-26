// Homework 34, problem 2: Leap years. This file is finished.
//
// Run the tests from this folder:
//   cd exercises/34/homework/02-leap-table
//   go test -v

package leap

// IsLeap reports whether year has 366 days. A year that divides by 4 is a leap
// year, except one that divides by 100, unless it also divides by 400.
func IsLeap(year int) bool {
	if year%400 == 0 {
		return true
	}
	if year%100 == 0 {
		return false
	}
	return year%4 == 0
}
