package main

import (
	"encoding/json"
	"errors"
	"fmt"
	"os"
	"slices"
	"sync"
)

// errNotFound is returned when no item has the asked-for ID.
var errNotFound = errors.New("item not found")

type item struct {
	ID       int    `json:"id"`
	Name     string `json:"name"`
	Quantity int    `json:"quantity"`
}

// storeFile is what the JSON file holds.
type storeFile struct {
	NextID int    `json:"next_id"`
	Items  []item `json:"items"`
}

// itemStore keeps the items in memory and in a JSON file. Its methods are
// safe to call from many requests at the same time.
type itemStore struct {
	path string

	mu     sync.Mutex // protects the fields below
	items  []item
	nextID int
}

// openItemStore loads the file at path. A missing file means an empty store.
func openItemStore(path string) (*itemStore, error) {
	s := &itemStore{path: path, items: []item{}, nextID: 1}

	data, err := os.ReadFile(path)
	if errors.Is(err, os.ErrNotExist) {
		return s, nil
	}
	if err != nil {
		return nil, err
	}

	var file storeFile
	err = json.Unmarshal(data, &file)
	if err != nil {
		return nil, fmt.Errorf("%s is not valid: %w", path, err)
	}
	if file.Items != nil {
		s.items = file.Items
	}
	if file.NextID > 0 {
		s.nextID = file.NextID
	}
	return s, nil
}

// All returns a copy of every item, in the order they were added.
func (s *itemStore) All() []item {
	s.mu.Lock()
	defer s.mu.Unlock()

	return slices.Clone(s.items)
}

// Get returns the item with this ID, or errNotFound.
func (s *itemStore) Get(id int) (item, error) {
	s.mu.Lock()
	defer s.mu.Unlock()

	for _, it := range s.items {
		if it.ID == id {
			return it, nil
		}
	}
	return item{}, errNotFound
}

// Add gives the item the next ID, saves, and returns it with its ID.
func (s *itemStore) Add(name string, quantity int) (item, error) {
	s.mu.Lock()
	defer s.mu.Unlock()

	it := item{ID: s.nextID, Name: name, Quantity: quantity}
	updated := append(slices.Clone(s.items), it)

	err := s.save(updated, s.nextID+1)
	if err != nil {
		return item{}, err
	}
	s.items = updated
	s.nextID++
	return it, nil
}

// Update replaces the name and quantity of the item with this ID, saves, and
// returns the updated item, or errNotFound. The ID never changes.
func (s *itemStore) Update(id int, name string, quantity int) (item, error) {
	s.mu.Lock()
	defer s.mu.Unlock()

	index := -1
	for i, it := range s.items {
		if it.ID == id {
			index = i
		}
	}
	if index == -1 {
		return item{}, errNotFound
	}

	updated := slices.Clone(s.items)
	updated[index].Name = name
	updated[index].Quantity = quantity

	err := s.save(updated, s.nextID)
	if err != nil {
		return item{}, err
	}
	s.items = updated
	return updated[index], nil
}

// Delete removes the item with this ID and saves, or returns errNotFound.
func (s *itemStore) Delete(id int) error {
	s.mu.Lock()
	defer s.mu.Unlock()

	index := -1
	for i, it := range s.items {
		if it.ID == id {
			index = i
		}
	}
	if index == -1 {
		return errNotFound
	}

	updated := slices.Delete(slices.Clone(s.items), index, index+1)
	err := s.save(updated, s.nextID)
	if err != nil {
		return err
	}
	s.items = updated
	return nil
}

// save writes a temporary file, then renames it over the real one, as in
// Chapter 44. The caller must hold s.mu.
func (s *itemStore) save(items []item, nextID int) error {
	data, err := json.MarshalIndent(storeFile{NextID: nextID, Items: items}, "", "  ")
	if err != nil {
		return err
	}

	temporary := s.path + ".tmp"
	err = os.WriteFile(temporary, data, 0644)
	if err != nil {
		return fmt.Errorf("save items: %w", err)
	}
	err = os.Rename(temporary, s.path)
	if err != nil {
		return fmt.Errorf("save items: %w", err)
	}
	return nil
}
