package main

import (
	"fmt"
	"net/http"
)

const address = "localhost:8080"

func handleHome(w http.ResponseWriter, r *http.Request) {
	fmt.Fprintln(w, "Hello from Go!")
}

func main() {
	http.HandleFunc("/", handleHome)

	fmt.Println("Server running at http://" + address)
	fmt.Println("Press Ctrl+C to stop it.")

	err := http.ListenAndServe(address, nil)
	if err != nil {
		fmt.Println("Could not start the server on " + address + ".")
		fmt.Println("Is another copy still running?")
		fmt.Println(err)
	}
}
