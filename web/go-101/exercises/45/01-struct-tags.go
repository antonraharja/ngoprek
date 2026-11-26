// Chapter 45 example: struct tags choose the names that JSON uses.
// This program has no server.
// Run with: go run exercises/45/01-struct-tags.go

package main

import (
	"encoding/json"
	"fmt"
)

type item struct {
	ID       int    `json:"id"`
	Name     string `json:"name"`
	Quantity int    `json:"quantity"`
	Note     string `json:"note,omitempty"`
}

func show(value any) {
	data, err := json.Marshal(value)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println(string(data))
}

func main() {
	show(item{ID: 1, Name: "Rice", Quantity: 2})
	show(item{ID: 2, Name: "Tea", Quantity: 1, Note: "green"})

	var fromText item
	text := `{"name": "Soap", "colour": "white"}`
	err := json.Unmarshal([]byte(text), &fromText)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Printf("%+v\n", fromText)

	var none []item
	show(none)
	show([]item{})
}
