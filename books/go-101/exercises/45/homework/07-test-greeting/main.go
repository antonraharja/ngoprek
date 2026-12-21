// Homework 45b, problem 2: Test a greeting API.
//
// This server is finished. Write the tests in main_test.go.
//
// Run from this folder:
//   cd exercises/45/homework/07-test-greeting
//   go run .
// Run its tests with: go test -v

package main

import (
	"encoding/json"
	"fmt"
	"net/http"
	"os"
	"unicode/utf8"
)

const maxNameLength = 20

type greetingReply struct {
	Greeting string `json:"greeting"`
}

type errorReply struct {
	Error string `json:"error"`
}

func writeJSON(w http.ResponseWriter, status int, value any) {
	data, err := json.MarshalIndent(value, "", "  ")
	if err != nil {
		fmt.Println("JSON error:", err)
		http.Error(w, "Internal Server Error", http.StatusInternalServerError)
		return
	}
	data = append(data, '\n')

	w.Header().Set("Content-Type", "application/json")
	w.WriteHeader(status)
	// An error here means the client has gone, so there is no one to tell.
	w.Write(data)
}

func writeError(w http.ResponseWriter, status int, message string) {
	writeJSON(w, status, errorReply{Error: message})
}

func handleGreet(w http.ResponseWriter, r *http.Request) {
	name := r.PathValue("name")
	if utf8.RuneCountInString(name) > maxNameLength {
		writeError(w, http.StatusBadRequest,
			fmt.Sprintf("the name can be at most %d characters", maxNameLength))
		return
	}
	writeJSON(w, http.StatusOK, greetingReply{Greeting: "Hello, " + name + "!"})
}

func routes() *http.ServeMux {
	mux := http.NewServeMux()
	mux.HandleFunc("GET /api/greet/{name}", handleGreet)
	return mux
}

func main() {
	fmt.Println("Server running at http://localhost:8080")
	fmt.Println("Press Ctrl+C to stop it.")

	err := http.ListenAndServe("localhost:8080", routes())
	if err != nil {
		fmt.Fprintln(os.Stderr, "Server stopped:", err)
		os.Exit(1)
	}
}
