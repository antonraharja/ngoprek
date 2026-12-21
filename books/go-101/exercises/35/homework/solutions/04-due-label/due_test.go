// Homework 35a, challenge: Due label. Solution.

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
		{"today, later", day(17, 23), "due today"},
		{"today, earlier", day(17, 1), "due today"},
		{"yesterday", day(16, 12), "overdue by 1 day"},
		{"three days ago", day(14, 8), "overdue by 3 days"},
		{"next month", time.Date(2025, time.September, 1, 0, 0, 0, 0, time.UTC), "due in 15 days"},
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

func TestLabelLateAtNight(t *testing.T) {
	now := day(17, 23)
	due := day(18, 1)

	got := Label(due, now)
	if got != "due tomorrow" {
		t.Errorf("two hours later, after midnight: got %q, want %q", got, "due tomorrow")
	}
}
