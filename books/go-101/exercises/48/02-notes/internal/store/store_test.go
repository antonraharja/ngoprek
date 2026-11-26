package store

import (
	"path/filepath"
	"testing"

	"notes/internal/note"
)

func TestAddThenOpenAgain(t *testing.T) {
	filename := filepath.Join(t.TempDir(), "notes.json")

	s, err := Open(filename)
	if err != nil {
		t.Fatalf("Open gave error %v", err)
	}
	added, err := s.Add(note.Note{Text: "buy milk"})
	if err != nil {
		t.Fatalf("Add gave error %v", err)
	}
	if added.ID != 1 {
		t.Errorf("the first note has ID %d, want 1", added.ID)
	}

	again, err := Open(filename)
	if err != nil {
		t.Fatalf("Open again gave error %v", err)
	}
	all := again.All()
	if len(all) != 1 || all[0].Text != "buy milk" {
		t.Errorf("after opening again the store has %+v", all)
	}
}
