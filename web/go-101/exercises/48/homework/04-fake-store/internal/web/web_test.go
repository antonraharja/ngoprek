package web

import (
	"io"
	"log/slog"
	"net/http"
	"net/http/httptest"
	"path/filepath"
	"strings"
	"testing"

	"scores/internal/store"
)

// send runs one request through handler and returns the recorder.
func send(handler http.Handler, method string, target string, body string) *httptest.ResponseRecorder {
	request := httptest.NewRequest(method, target, strings.NewReader(body))
	recorder := httptest.NewRecorder()
	handler.ServeHTTP(recorder, request)
	return recorder
}

// TODO: replace the file store in this test with a memory store, and add a
// test with a store whose Add always fails. The API must then answer 500.

func TestAddThenList(t *testing.T) {
	s, err := store.Open(filepath.Join(t.TempDir(), "scores.json"))
	if err != nil {
		t.Fatal(err)
	}
	logger := slog.New(slog.NewTextHandler(io.Discard, nil))
	handler := New(s, logger).Handler()

	response := send(handler, "POST", "/api/scores", `{"player": "Keiko", "points": 40}`)
	if response.Code != http.StatusCreated {
		t.Fatalf("POST gave status %d, want 201", response.Code)
	}

	response = send(handler, "GET", "/api/scores", "")
	want := `[{"player":"Keiko","points":40}]`
	if response.Body.String() != want {
		t.Errorf("GET gave %s, want %s", response.Body, want)
	}
}
