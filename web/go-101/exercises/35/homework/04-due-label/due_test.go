// Homework 35, challenge: Due label.
//
// TODO: add rows for "due today", "overdue by 1 day", "overdue by 3 days", and
// a due date late at night that is only a few hours after now.

package due

import (
	"testing"
	"time"
)

// day makes a time on 2025-08-<d> at the given hour.
func day(d int, hour int) time.Time {
	return time.Date(2025, time.August, d, hour, 0, 0, 0, time.UTC)
}

func TestLabel(t *testing.T) {
	now := day(17, 10)

	tests := []struct {
		name string
		due  time.Time
		want string
	}{
		{"tomorrow", day(18, 9), "due tomorrow"},
		{"in five days", day(22, 12), "due in 5 days"},
	}

	for _, tc := range tests {
		t.Run(tc.name, func(t *testing.T) {
			got := Label(tc.due, now)
			if got != tc.want {
				t.Errorf("Label(%s) = %q, want %q", tc.due.Format("Jan 2 15:04"), got, tc.want)
			}
		})
	}
}
