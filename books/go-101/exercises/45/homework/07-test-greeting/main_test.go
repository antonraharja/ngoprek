// Homework 45b, problem 2: Test a greeting API.
//
// Write the three tests below.

package main

import (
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

// TestGreet is table-driven. For each name, GET /api/greet/<name> must give
// status 200 and the greeting "Hello, <name>!", read from the JSON body.
// Try Ada, and Ada Lovelace. A space in a path is written %20, so the target
// is "/api/greet/Ada%20Lovelace", and the handler gets "Ada Lovelace".
func TestGreet(t *testing.T) {
	t.Skip("TODO: write this test")
}

// TestGreetTooLong sends a name of 21 letters. It must give status 400, and
// a JSON body whose error is "the name can be at most 20 characters".
func TestGreetTooLong(t *testing.T) {
	t.Skip("TODO: write this test")
}

// TestWrongMethod sends POST /api/greet/Ada. The router must answer 405, with
// the header Allow listing GET.
func TestWrongMethod(t *testing.T) {
	t.Skip("TODO: write this test")
}
