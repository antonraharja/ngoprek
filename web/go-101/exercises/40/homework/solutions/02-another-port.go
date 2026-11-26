package main

import (
	"fmt"
	"net/http"
)

func handleHome(w http.ResponseWriter, r *http.Request) {
	fmt.Fprintln(w, "Hello from port 8081!")
}

func main() {
	http.HandleFunc("/", handleHome)

	fmt.Println("Server running at http://localhost:8081")
	fmt.Println("Press Ctrl+C to stop it.")

	err := http.ListenAndServe("localhost:8081", nil)
	if err != nil {
		fmt.Println("Server stopped:", err)
	}
}
