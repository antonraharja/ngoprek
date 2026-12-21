// Homework 45, problem 1: Recipes in JSON. Solution.
//
// Run with: go run exercises/45/homework/solutions/05-recipe-json.go

package main

import (
	"encoding/json"
	"fmt"
)

type recipe struct {
	Name        string   `json:"name"`
	Minutes     int      `json:"minutes"`
	Ingredients []string `json:"ingredients"`
	Note        string   `json:"note,omitempty"`
}

// newRecipe makes a recipe with an empty list of ingredients, so that the
// list is written as [] and not as null.
func newRecipe(name string, minutes int) recipe {
	return recipe{Name: name, Minutes: minutes, Ingredients: []string{}}
}

func main() {
	omelette := newRecipe("Omelette", 10)
	omelette.Ingredients = append(omelette.Ingredients, "eggs", "butter", "salt")
	omelette.Note = "Keep the heat low."

	soup := newRecipe("Soup", 40)

	data, err := json.MarshalIndent([]recipe{omelette, soup}, "", "  ")
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println(string(data))

	text := `{"name": "Toast", "Minutes": 3, "ingredients": ["bread"], "rating": 5}`
	var toast recipe
	err = json.Unmarshal([]byte(text), &toast)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Printf("%+v\n", toast)
}
