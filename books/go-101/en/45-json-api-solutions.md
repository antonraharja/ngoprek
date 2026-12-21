# 45. JSON in and out — Homework solutions

The solutions are in `exercises/45/homework/solutions/`. Both are single files, run from
your `Go` folder.

## Problem 1 — Recipes in JSON

**Problem.** Write recipes as JSON with chosen names, make sure an empty list shows as
`[]`, and read a recipe back.

**How to think about it.** The tags are the same kind as in `item`, with one new field
type: a slice of strings. `encoding/json` writes a slice as a JSON array, whether the
slice stands alone or sits inside a struct. The trap from the chapter applies to fields
too: a struct made with `recipe{Name: "Soup"}` has a `nil` slice, which becomes `null`.
So `newRecipe` sets `Ingredients` to `[]string{}`, and every recipe is made with it.
Adding ingredients is `append`, as for any slice. When reading, the name `"Minutes"`
matches the tag `minutes`, because case does not matter, and `"rating"` has no field, so
it is skipped.

**Worked solution.**

```go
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
```

Output:

    [
      {
        "name": "Omelette",
        "minutes": 10,
        "ingredients": [
          "eggs",
          "butter",
          "salt"
        ],
        "note": "Keep the heat low."
      },
      {
        "name": "Soup",
        "minutes": 40,
        "ingredients": []
      }
    ]
    {Name:Toast Minutes:3 Ingredients:[bread] Note:}

**Common mistakes.**

- Making the soup with `recipe{Name: "Soup", Minutes: 40}`. The program runs, but the
  soup shows `"ingredients": null`, and a client that loops over the list may break.
- Writing `json:"note, omitempty"` with a space. The program still compiles, but the
  option is not recognised, and the soup gets `"note": ""`. VS Code marks the tag with a
  warning about a suspicious space.
- Expecting `json.Unmarshal` to refuse `"rating"`. It skips unknown fields. Refusing them
  needs a decoder with `DisallowUnknownFields`, as in the next problem.

## Problem 2 — A strict order reader

**Problem.** Read an order strictly, then check its values, and tell the two kinds of
failure apart.

**How to think about it.** `decodeOrder` is `decodeInput` from the chapter with another
struct. It answers one question: is this JSON one object of the right shape? It cannot
tell whether `30` is too many, or whether `"   "` is a real product. That is
`checkOrder`'s job, and it runs only when decoding worked. Keeping them apart lets `main`
print a different word for each: `Invalid JSON` is a body the reader cannot use at all,
and `Refused` is a body that is well formed but asks for something not allowed. A missing
`quantity` is not a decoding error. It keeps the zero value, `0`, and the check refuses
it. Trim the product before the check, or `"   "` counts as a name.

**Worked solution.**

```go
// checkOrder checks the values that decoding cannot check.
func checkOrder(o order) error {
	if o.Product == "" {
		return errors.New("the product is empty")
	}
	if o.Quantity < 1 || o.Quantity > 10 {
		return errors.New("the quantity must be from 1 to 10")
	}
	return nil
}

	for _, body := range bodies {
		o, err := decodeOrder(strings.NewReader(body))
		if err != nil {
			fmt.Println("Invalid JSON:", err)
			continue
		}

		o.Product = strings.TrimSpace(o.Product)
		err = checkOrder(o)
		if err != nil {
			fmt.Println("Refused:", err)
			continue
		}
		fmt.Printf("OK: %d x %s\n", o.Quantity, o.Product)
	}
```

Output:

    OK: 3 x Tea
    Refused: the quantity must be from 1 to 10
    Refused: the product is empty
    Refused: the quantity must be from 1 to 10
    Invalid JSON: json: unknown field "amount"
    Invalid JSON: the body must hold one JSON object only

**Common mistakes.**

- Checking the product before trimming it. Then `"   "` passes the check, and the program
  prints `OK: 1 x` followed by spaces.
- Using `json.Unmarshal`. `{"product": "Tea", "amount": 3}` is then accepted, with a
  quantity of 0, and only the check stops it, with a message about the quantity that does
  not help the sender find the typo.
- Leaving out the second `Decode`. The last body then counts as `OK: 3 x Tea`, and the
  stray `]` after it is never noticed.

## Done?

You can now write structs as JSON with the names you choose, and read JSON strictly.
[Chapter 45a](45a-items-api.html) puts both behind the routes of a JSON API.
