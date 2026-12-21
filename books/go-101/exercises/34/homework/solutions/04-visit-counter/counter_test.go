// Homework 34a, challenge: Visit counter. Solution.

package counter

import (
	"os"
	"path/filepath"
	"testing"
)

func TestNextCountsUp(t *testing.T) {
	filename := filepath.Join(t.TempDir(), "visits.txt")

	for want := 1; want <= 3; want++ {
		got, err := Next(filename)
		if err != nil {
			t.Fatalf("call %d: %v", want, err)
		}
		if got != want {
			t.Errorf("call %d returned %d, want %d", want, got, want)
		}
	}
}

func TestNextSeparateFiles(t *testing.T) {
	dir := t.TempDir()
	first := filepath.Join(dir, "first.txt")
	second := filepath.Join(dir, "second.txt")

	_, err := Next(first)
	if err != nil {
		t.Fatalf("Next(first): %v", err)
	}
	_, err = Next(first)
	if err != nil {
		t.Fatalf("Next(first): %v", err)
	}

	got, err := Next(second)
	if err != nil {
		t.Fatalf("Next(second): %v", err)
	}
	if got != 1 {
		t.Errorf("Next(second) = %d, want 1", got)
	}
}

func TestNextNotANumber(t *testing.T) {
	filename := filepath.Join(t.TempDir(), "visits.txt")
	err := os.WriteFile(filename, []byte("abc\n"), 0644)
	if err != nil {
		t.Fatalf("setting up: %v", err)
	}

	_, err = Next(filename)
	if err == nil {
		t.Fatal("Next on a file holding \"abc\" gave no error")
	}
}
