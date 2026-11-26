// Package greeting picks a greeting for a time of day.

package greeting

import "time"

// For returns a greeting that suits the time now. It takes the time as a
// parameter, so that a test can pass in any time it likes.
func For(now time.Time) string {
	hour := now.Hour()
	switch {
	case hour < 5:
		return "Good night"
	case hour < 12:
		return "Good morning"
	case hour < 18:
		return "Good afternoon"
	default:
		return "Good evening"
	}
}
