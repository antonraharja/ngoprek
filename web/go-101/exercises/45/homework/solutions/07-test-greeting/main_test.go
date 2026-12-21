// Homework 45b, problem 2: Test a greeting API. Solution.

package main

import (
	"encoding/json"
	"net/http"
	"net/http/httptest"
	"strings"
	"testing"
)

// send runs one request through the routes and returns what was written.
func send(method string, target string, body string) *httptest.ResponseRecorder {
	request := httptest.NewRequest(method, target, strings.NewReader(body))
	recorder := httptest.NewRecorder()
	routes().ServeHTTP(recorder, request)
	return recorder
}

func TestGreet(t *testing.T) {
	tests := []struct {
		name   string
		target string
		want   string
	}{
		{"one word", "/api/greet/Ada", "Hello, Ada!"},
		{"with a space", "/api/greet/Ada%20Lovelace", "Hello, Ada Lovelace!"},
	}

	for _, test := range tests {
		t.Run(test.name, func(t *testing.T) {
			response := send("GET", test.target, "")
			if response.Code != http.StatusOK {
				t.Fatalf("status = %d, want %d", response.Code, http.StatusOK)
			}

			var reply greetingReply
			err := json.Unmarshal(response.Body.Bytes(), &reply)
			if err != nil {
				t.Fatalf("the body %q is not a greeting: %v", response.Body, err)
			}
			if reply.Greeting != test.want {
				t.Errorf("greeting = %q, want %q", reply.Greeting, test.want)
			}
		})
	}
}

func TestGreetTooLong(t *testing.T) {
	response := send("GET", "/api/greet/"+strings.Repeat("a", 21), "")
	if response.Code != http.StatusBadRequest {
		t.Fatalf("status = %d, want %d", response.Code, http.StatusBadRequest)
	}

	var reply errorReply
	err := json.Unmarshal(response.Body.Bytes(), &reply)
	if err != nil {
		t.Fatalf("the body %q is not an error reply: %v", response.Body, err)
	}
	want := "the name can be at most 20 characters"
	if reply.Error != want {
		t.Errorf("error = %q, want %q", reply.Error, want)
	}
}

func TestWrongMethod(t *testing.T) {
	response := send("POST", "/api/greet/Ada", "")
	if response.Code != http.StatusMethodNotAllowed {
		t.Fatalf("status = %d, want %d", response.Code, http.StatusMethodNotAllowed)
	}
	if got := response.Header().Get("Allow"); !strings.Contains(got, "GET") {
		t.Errorf("Allow = %q, want it to list GET", got)
	}
}
