// Homework 31, problem 2: Another port.
//
// Make the server listen on port 8081 instead of 8080. Change the two lines
// that print the address too, so that they tell the truth.
//
// Run with: go run exercises/40/homework/02-another-port.go

package main

import (
	"fmt"
	"net/http"
)

func handleHome(w http.ResponseWriter, r *http.Request) {
	// TODO: write your reply here, in place of this placeholder line:
	fmt.Fprintln(w, "TODO: replace this line")
}

func main() {
	http.HandleFunc("/", handleHome)

	fmt.Println("Server running at http://localhost:8080")
	fmt.Println("Press Ctrl+C to stop it.")

	err := http.ListenAndServe("localhost:8080", nil)
	if err != nil {
		fmt.Println("Server stopped:", err)
	}
}
