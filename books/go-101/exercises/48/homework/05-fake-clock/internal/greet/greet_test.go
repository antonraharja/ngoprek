package greet

import (
	"strings"
	"testing"
)

// TestGreeting can only check the parts that do not depend on the time.
//
// TODO: write a fakeClock, a struct with a time.Time field that its Now
// method returns. Then replace this test with a table: for 08:00, 11:59,
// 12:00, 17:59 and 18:00, make a Greeter with a fakeClock set to that time,
// and check the whole greeting.
func TestGreeting(t *testing.T) {
	got := Greeting("Keiko")
	if !strings.HasPrefix(got, "Good ") || !strings.HasSuffix(got, ", Keiko.") {
		t.Errorf("Greeting(\"Keiko\") = %q", got)
	}
}
