// Tests for package greeting, with fixed times in place of time.Now.

package greeting

import (
	"testing"
	"time"
)

func TestFor(t *testing.T) {
	tests := []struct {
		hour int
		want string
	}{
		{0, "Good night"},
		{4, "Good night"},
		{5, "Good morning"},
		{11, "Good morning"},
		{12, "Good afternoon"},
		{17, "Good afternoon"},
		{18, "Good evening"},
		{23, "Good evening"},
	}

	for _, tc := range tests {
		now := time.Date(2025, time.August, 17, tc.hour, 30, 0, 0, time.UTC)
		got := For(now)
		if got != tc.want {
			t.Errorf("For(%s) = %q, want %q", now.Format("15:04"), got, tc.want)
		}
	}
}
