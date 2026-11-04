// Homework 35, challenge: A to-do list.
//
//   GET  /             shows the list and a form
//   POST /tasks        adds a task from the form value "name"
//   POST /delete/{n}   removes the task at index n, counting from 0
//
// Both POST routes redirect to / with status 303. An empty or long name replies
// with status 400. An n that is not a whole number replies with 400, and an n
// with no matching task replies with 404. Save the list to todo.json in the
// folder you run the program from, load it at start, and protect it with a
// mutex. Each task on the page needs a small form of its own, with its own
// action, to delete it. {{range $i, $task := .}} gives you the index as well.
//
// Run with: go run exercises/35/homework/04-todo-list.go

package main

import (
	"fmt"
	"net/http"
)

const todoFile = "todo.json"

func handleHome(w http.ResponseWriter, r *http.Request) {
	// TODO: write your code here, in place of this placeholder line:
	fmt.Fprintln(w, "TODO: replace this line, and save to", todoFile)
}

// TODO: add the rest of the program here.

func main() {
	http.HandleFunc("GET /{$}", handleHome)

	fmt.Println("Server running at http://localhost:8080")
	fmt.Println("Press Ctrl+C to stop it.")

	err := http.ListenAndServe("localhost:8080", nil)
	if err != nil {
		fmt.Println("Server stopped:", err)
	}
}
