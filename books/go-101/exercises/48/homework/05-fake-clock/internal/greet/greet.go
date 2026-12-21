// Package greet greets people by the time of day.
//
// TODO: Greeting reads the clock itself, with time.Now(), so a test cannot
// choose the time. Change the package so that:
//   - it declares an interface Clock, with one method: Now() time.Time
//   - a struct Greeter holds a Clock, and New(clock Clock) *Greeter makes one
//   - Greeting becomes a method of *Greeter, and asks its clock for the time
package greet

import "time"

// Greeting returns "Good morning, <name>." before 12:00, "Good afternoon,
// <name>." before 18:00, and "Good evening, <name>." from 18:00.
func Greeting(name string) string {
	hour := time.Now().Hour()
	switch {
	case hour < 12:
		return "Good morning, " + name + "."
	case hour < 18:
		return "Good afternoon, " + name + "."
	default:
		return "Good evening, " + name + "."
	}
}
