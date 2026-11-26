// Chapter 34 example: the tests for package words.

package words

import "testing"

func TestCount(t *testing.T) {
	got := Count("the quick brown fox")
	if got != 4 {
		t.Errorf("Count(\"the quick brown fox\") = %d, want 4", got)
	}

	got = Count("  two   words  ")
	if got != 2 {
		t.Errorf("Count(\"  two   words  \") = %d, want 2", got)
	}
}

func TestShout(t *testing.T) {
	got := Shout("hello")
	if got != "HELLO!" {
		t.Errorf("Shout(\"hello\") = %q, want %q", got, "HELLO!")
	}
}
