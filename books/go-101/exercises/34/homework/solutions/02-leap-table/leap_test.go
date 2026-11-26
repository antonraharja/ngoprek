// Homework 34, problem 2: Leap years. Solution.

package leap

import "testing"

func TestIsLeap(t *testing.T) {
	tests := []struct {
		name string
		year int
		want bool
	}{
		{"divides by 4", 2024, true},
		{"does not divide by 4", 2023, false},
		{"divides by 100", 1900, false},
		{"divides by 400", 2000, true},
	}

	for _, tc := range tests {
		t.Run(tc.name, func(t *testing.T) {
			got := IsLeap(tc.year)
			if got != tc.want {
				t.Errorf("IsLeap(%d) = %t, want %t", tc.year, got, tc.want)
			}
		})
	}
}
