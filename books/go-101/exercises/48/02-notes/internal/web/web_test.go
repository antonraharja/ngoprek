package web

import (
	"encoding/json"
	"errors"
	"io"
	"log/slog"
	"net/http"
	"net/http/httptest"
	"net/url"
	"slices"
	"strings"
	"testing"

	"notes/internal/note"
)

// memoryStore keeps notes in a slice. It has the methods of Store, so the
// tests need no file. Each test makes its own, so it needs no mutex.
type memoryStore struct {
	notes []note.Note
}

func (m *memoryStore) All() []note.Note {
	return slices.Clone(m.notes)
}

func (m *memoryStore) Add(n note.Note) (note.Note, error) {
	n.ID = len(m.notes) + 1
	m.notes = append(m.notes, n)
	return n, nil
}

// brokenStore is a memoryStore whose Add always fails, like a full disk. It
// embeds memoryStore for All, and has its own Add.
type brokenStore struct {
	memoryStore
}

func (b *brokenStore) Add(n note.Note) (note.Note, error) {
	return note.Note{}, errors.New("disk full")
}

// newTestHandler returns the routes of an App that uses store, with a logger
// that throws its lines away.
func newTestHandler(t *testing.T, store Store) http.Handler {
	t.Helper()
	logger := slog.New(slog.NewTextHandler(io.Discard, nil))
	app, err := New(store, logger, "test")
	if err != nil {
		t.Fatalf("New gave error %v", err)
	}
	return app.Handler()
}

// postNote sends the form with this text, and returns the recorder.
func postNote(handler http.Handler, text string) *httptest.ResponseRecorder {
	form := url.Values{"text": {text}}
	request := httptest.NewRequest("POST", "/notes", strings.NewReader(form.Encode()))
	request.Header.Set("Content-Type", "application/x-www-form-urlencoded")
	recorder := httptest.NewRecorder()
	handler.ServeHTTP(recorder, request)
	return recorder
}

func TestAddNote(t *testing.T) {
	memory := &memoryStore{}
	handler := newTestHandler(t, memory)

	response := postNote(handler, "  buy milk  ")
	if response.Code != http.StatusSeeOther {
		t.Fatalf("status = %d, want 303", response.Code)
	}
	if len(memory.notes) != 1 || memory.notes[0].Text != "buy milk" {
		t.Errorf("the store has %+v, want one note: buy milk", memory.notes)
	}
}

func TestEmptyNote(t *testing.T) {
	memory := &memoryStore{}
	handler := newTestHandler(t, memory)

	response := postNote(handler, "   ")
	if response.Code != http.StatusBadRequest {
		t.Errorf("status = %d, want 400", response.Code)
	}
	if !strings.Contains(response.Body.String(), "the note is empty") {
		t.Errorf("the page does not show the error")
	}
	if len(memory.notes) != 0 {
		t.Errorf("an empty note was saved")
	}
}

func TestSaveFails(t *testing.T) {
	handler := newTestHandler(t, &brokenStore{})

	response := postNote(handler, "buy milk")
	if response.Code != http.StatusInternalServerError {
		t.Errorf("status = %d, want 500", response.Code)
	}
}

func TestListAPI(t *testing.T) {
	memory := &memoryStore{}
	memory.Add(note.Note{Text: "buy milk"})
	memory.Add(note.Note{Text: "call Arif"})
	handler := newTestHandler(t, memory)

	request := httptest.NewRequest("GET", "/api/notes", nil)
	recorder := httptest.NewRecorder()
	handler.ServeHTTP(recorder, request)

	var notes []note.Note
	err := json.NewDecoder(recorder.Body).Decode(&notes)
	if err != nil {
		t.Fatalf("the reply is not JSON: %v", err)
	}
	if len(notes) != 2 || notes[1].ID != 2 || notes[1].Text != "call Arif" {
		t.Errorf("the API gave %+v", notes)
	}
}
