// Homework 34, problem 1: Clamp test. Solution.

package clamp

import "testing"

func TestClamp(t *testing.T) {
	got := Clamp(5, 0, 10)
	if got != 5 {
		t.Errorf("Clamp(5, 0, 10) = %d, want 5", got)
	}

	got = Clamp(-3, 0, 10)
	if got != 0 {
		t.Errorf("Clamp(-3, 0, 10) = %d, want 0", got)
	}

	got = Clamp(99, 0, 10)
	if got != 10 {
		t.Errorf("Clamp(99, 0, 10) = %d, want 10", got)
	}
}
