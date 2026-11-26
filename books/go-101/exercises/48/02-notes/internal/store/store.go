// Package store keeps notes in a JSON file. Its methods may be called by many
// requests at the same time.
package store

import (
	"encoding/json"
	"errors"
	"fmt"
	"os"
	"slices"
	"sync"

	"notes/internal/note"
)

// File is a store saved to a JSON file. Make one with Open.
type File struct {
	mu       sync.Mutex // protects notes and the file
	filename string
	notes    []note.Note
}

// Open loads the store from a file. A file that does not exist yet gives an
// empty store.
func Open(filename string) (*File, error) {
	s := &File{filename: filename, notes: []note.Note{}}

	data, err := os.ReadFile(filename)
	if errors.Is(err, os.ErrNotExist) {
		return s, nil
	}
	if err != nil {
		return nil, err
	}
	err = json.Unmarshal(data, &s.notes)
	if err != nil {
		return nil, fmt.Errorf("%s is not valid: %w", filename, err)
	}
	return s, nil
}

// All returns a copy of the notes.
func (s *File) All() []note.Note {
	s.mu.Lock()
	defer s.mu.Unlock()

	return slices.Clone(s.notes)
}

// Add gives the note the next ID, saves, and returns the note with its ID. If
// saving fails, the store stays as it was.
func (s *File) Add(n note.Note) (note.Note, error) {
	s.mu.Lock()
	defer s.mu.Unlock()

	n.ID = 1
	if len(s.notes) > 0 {
		n.ID = s.notes[len(s.notes)-1].ID + 1
	}
	updated := append(slices.Clone(s.notes), n)

	data, err := json.MarshalIndent(updated, "", "  ")
	if err != nil {
		return note.Note{}, err
	}
	temporary := s.filename + ".tmp"
	err = os.WriteFile(temporary, data, 0644)
	if err != nil {
		return note.Note{}, err
	}
	err = os.Rename(temporary, s.filename)
	if err != nil {
		return note.Note{}, err
	}

	s.notes = updated
	return n, nil
}
