package main

import (
	"errors"
	"testing"
)

func newTestStore(t *testing.T) *Store {
	t.Helper()
	s, err := OpenStore(":memory:")
	if err != nil {
		t.Fatal(err)
	}
	t.Cleanup(func() { s.Close() })
	return s
}

func mustUser(t *testing.T, s *Store, name string) int64 {
	t.Helper()
	id, err := s.CreateUser(name, []byte("hash"))
	if err != nil {
		t.Fatal(err)
	}
	return id
}

func TestCreateUserDuplicate(t *testing.T) {
	s := newTestStore(t)
	mustUser(t, s, "ana")
	if _, err := s.CreateUser("ana", []byte("x")); !errors.Is(err, ErrDuplicate) {
		t.Fatalf("got %v, want ErrDuplicate", err)
	}
}

func TestListSnippetsVisibility(t *testing.T) {
	s := newTestStore(t)
	ana := mustUser(t, s, "ana")
	budi := mustUser(t, s, "budi")
	s.CreateSnippet(Snippet{OwnerID: ana, Title: "public", Body: "x", Public: true})
	s.CreateSnippet(Snippet{OwnerID: ana, Title: "private", Body: "x", Public: false})

	tests := []struct {
		name   string
		viewer int64
		want   int
	}{
		{"visitor", 0, 1},
		{"owner", ana, 2},
		{"other user", budi, 1},
	}
	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			got, err := s.ListSnippets(tt.viewer, "", "", 10, 0)
			if err != nil {
				t.Fatal(err)
			}
			if len(got) != tt.want {
				t.Errorf("got %d snippets, want %d", len(got), tt.want)
			}
		})
	}
}

func TestListSnippetsSearchEscapesWildcards(t *testing.T) {
	s := newTestStore(t)
	ana := mustUser(t, s, "ana")
	s.CreateSnippet(Snippet{OwnerID: ana, Title: "100% done", Body: "x", Public: true})
	s.CreateSnippet(Snippet{OwnerID: ana, Title: "1000 done", Body: "x", Public: true})

	got, err := s.ListSnippets(0, "100%", "", 10, 0)
	if err != nil {
		t.Fatal(err)
	}
	if len(got) != 1 || got[0].Title != "100% done" {
		t.Fatalf("got %+v, want only %q", got, "100% done")
	}
}

func TestDeleteSnippetOnlyOwner(t *testing.T) {
	s := newTestStore(t)
	ana := mustUser(t, s, "ana")
	budi := mustUser(t, s, "budi")
	id, _ := s.CreateSnippet(Snippet{OwnerID: ana, Title: "t", Body: "b", Public: true})

	if err := s.DeleteSnippet(id, budi); !errors.Is(err, ErrNotFound) {
		t.Fatalf("delete by other user: got %v, want ErrNotFound", err)
	}
	if err := s.DeleteSnippet(id, ana); err != nil {
		t.Fatalf("delete by owner: %v", err)
	}
}
