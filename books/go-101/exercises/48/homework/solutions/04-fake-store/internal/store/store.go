// Package store keeps scores in a JSON file. Its methods may be called by many
// requests at the same time.
package store

import (
	"encoding/json"
	"errors"
	"fmt"
	"os"
	"slices"
	"sync"

	"scores/internal/score"
)

// File is a store saved to a JSON file. Make one with Open.
type File struct {
	mu       sync.Mutex // protects scores and the file
	filename string
	scores   []score.Score
}

// Open loads the store from a file. A file that does not exist yet gives an
// empty store.
func Open(filename string) (*File, error) {
	s := &File{filename: filename, scores: []score.Score{}}

	data, err := os.ReadFile(filename)
	if errors.Is(err, os.ErrNotExist) {
		return s, nil
	}
	if err != nil {
		return nil, err
	}
	err = json.Unmarshal(data, &s.scores)
	if err != nil {
		return nil, fmt.Errorf("%s is not valid: %w", filename, err)
	}
	return s, nil
}

// List returns a copy of the scores.
func (s *File) List() []score.Score {
	s.mu.Lock()
	defer s.mu.Unlock()

	return slices.Clone(s.scores)
}

// Add saves one more score. If saving fails, the store stays as it was.
func (s *File) Add(sc score.Score) error {
	s.mu.Lock()
	defer s.mu.Unlock()

	updated := append(slices.Clone(s.scores), sc)
	data, err := json.MarshalIndent(updated, "", "  ")
	if err != nil {
		return err
	}
	temporary := s.filename + ".tmp"
	err = os.WriteFile(temporary, data, 0644)
	if err != nil {
		return err
	}
	err = os.Rename(temporary, s.filename)
	if err != nil {
		return err
	}
	s.scores = updated
	return nil
}
