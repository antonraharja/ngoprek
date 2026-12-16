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

func TestCreateAndGet(t *testing.T) {
	s := newTestStore(t)
	id, err := s.CreateSnippet("hello", "world")
	if err != nil {
		t.Fatal(err)
	}
	got, err := s.Snippet(id)
	if err != nil {
		t.Fatal(err)
	}
	if got.Title != "hello" || got.Body != "world" {
		t.Fatalf("got %+v", got)
	}
}

func TestSnippetNotFound(t *testing.T) {
	s := newTestStore(t)
	if _, err := s.Snippet(42); !errors.Is(err, ErrNotFound) {
		t.Fatalf("got %v, want ErrNotFound", err)
	}
}

func TestListSnippetsNewestFirst(t *testing.T) {
	s := newTestStore(t)
	s.CreateSnippet("first", "x")
	s.CreateSnippet("second", "x")
	s.CreateSnippet("third", "x")

	got, err := s.ListSnippets("", 2)
	if err != nil {
		t.Fatal(err)
	}
	if len(got) != 2 || got[0].Title != "third" || got[1].Title != "second" {
		t.Fatalf("got %+v, want third and second", got)
	}
}

func TestListSnippetsSearchEscapesWildcards(t *testing.T) {
	s := newTestStore(t)
	s.CreateSnippet("100% done", "x")
	s.CreateSnippet("1000 done", "x")

	got, err := s.ListSnippets("100%", 10)
	if err != nil {
		t.Fatal(err)
	}
	if len(got) != 1 || got[0].Title != "100% done" {
		t.Fatalf("got %+v, want only %q", got, "100% done")
	}
}
