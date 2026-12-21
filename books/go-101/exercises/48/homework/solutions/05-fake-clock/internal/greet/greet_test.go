package greet

import (
	"testing"
	"time"
)

// fakeClock is a clock that always says the same time.
type fakeClock struct {
	now time.Time
}

func (c fakeClock) Now() time.Time {
	return c.now
}

func TestGreeting(t *testing.T) {
	tests := []struct {
		hour, minute int
		want         string
	}{
		{8, 0, "Good morning, Keiko."},
		{11, 59, "Good morning, Keiko."},
		{12, 0, "Good afternoon, Keiko."},
		{17, 59, "Good afternoon, Keiko."},
		{18, 0, "Good evening, Keiko."},
	}
	for _, tt := range tests {
		clock := fakeClock{now: time.Date(2026, 11, 26, tt.hour, tt.minute, 0, 0, time.UTC)}
		got := New(clock).Greeting("Keiko")
		if got != tt.want {
			t.Errorf("at %02d:%02d, Greeting = %q, want %q", tt.hour, tt.minute, got, tt.want)
		}
	}
}
