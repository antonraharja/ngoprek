// Homework 45, problem 1: Recipes in JSON.
//
// 1. Give recipe struct tags, so that the names in JSON are name, minutes,
//    ingredients and note. Leave note out when it is empty.
// 2. Write newRecipe(name, minutes), which returns a recipe whose
//    Ingredients is an empty slice, not nil.
// 3. In main, make an omelette (10 minutes; eggs, butter, salt; the note
//    "Keep the heat low.") and a soup (40 minutes, no ingredients yet).
//    Print both, as one JSON array, with json.MarshalIndent. The soup must
//    show "ingredients": [], not null.
// 4. Read the text in main with json.Unmarshal into a recipe, and print it
//    with %+v. What happens to "Minutes" and to "rating"?
//
// You need the encoding/json package.
// Write the code that uses it first. When you save, VS Code adds the
// import for you. An import added by hand before any code uses it is
// removed again when you save. The import block should end up as:
//   import (
//       "encoding/json"
//       "fmt"
//   )
//
// Run with: go run exercises/45/homework/05-recipe-json.go

package main

import "fmt"

type recipe struct {
	Name        string
	Minutes     int
	Ingredients []string
	Note        string
}

// TODO: write newRecipe here.

func main() {
	text := `{"name": "Toast", "Minutes": 3, "ingredients": ["bread"], "rating": 5}`

	// TODO: write your code here, in place of these placeholder lines:
	_ = text
	fmt.Println("TODO: replace this line")
}
