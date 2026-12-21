// Package greet greets people by the time of day.
package greet

import "time"

// Clock is what a Greeter needs from a clock: the time now.
type Clock interface {
	Now() time.Time
}

// Greeter makes greetings with the time from its clock. Make one with New.
type Greeter struct {
	clock Clock
}

// New returns a Greeter that asks this clock for the time.
func New(clock Clock) *Greeter {
	return &Greeter{clock: clock}
}

// Greeting returns "Good morning, <name>." before 12:00, "Good afternoon,
// <name>." before 18:00, and "Good evening, <name>." from 18:00.
func (g *Greeter) Greeting(name string) string {
	hour := g.clock.Now().Hour()
	switch {
	case hour < 12:
		return "Good morning, " + name + "."
	case hour < 18:
		return "Good afternoon, " + name + "."
	default:
		return "Good evening, " + name + "."
	}
}
