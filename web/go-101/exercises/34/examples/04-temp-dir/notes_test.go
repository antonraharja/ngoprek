// Chapter 34a example: t.TempDir gives each test a fresh, empty folder.

package notes

import (
	"errors"
	"os"
	"path/filepath"
	"slices"
	"testing"
)

func TestSaveThenLoad(t *testing.T) {
	filename := filepath.Join(t.TempDir(), "notes.txt")
	want := []string{"buy milk", "call Arif"}

	err := Save(filename, want)
	if err != nil {
		t.Fatalf("Save: %v", err)
	}

	got, err := Load(filename)
	if err != nil {
		t.Fatalf("Load: %v", err)
	}
	if !slices.Equal(got, want) {
		t.Errorf("Load gave %q, want %q", got, want)
	}
}

func TestLoadMissingFile(t *testing.T) {
	filename := filepath.Join(t.TempDir(), "missing.txt")

	_, err := Load(filename)
	if !errors.Is(err, os.ErrNotExist) {
		t.Errorf("Load of a missing file: error = %v, want os.ErrNotExist", err)
	}
}
