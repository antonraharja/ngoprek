// Homework 34, problem 2: Leap years.
//
// Turn this test into a table-driven test. Each row has a name, a year and the
// answer you want. Cover at least: 2024 (leap), 2023 (not), 1900 (not, divides
// by 100) and 2000 (leap, divides by 400). Run each row with t.Run.
//
// Then run only the row for 1900, using -run.

package leap

import "testing"

func TestIsLeap(t *testing.T) {
	// TODO: replace this single check with a table and t.Run.
	if !IsLeap(2024) {
		t.Errorf("IsLeap(2024) = false, want true")
	}
}
