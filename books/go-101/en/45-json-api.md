# 45. JSON in and out

Part 9 built pages for people: a browser asks, and the server replies with HTML. Part 10
is about the apps that people actually run, and many of those talk to *programs*, not
people. A phone app, a script, or another server asks for data, gets it back as JSON,
and decides for itself how to show it. A server that answers programs like this is
called an **API** (application programming interface).

This chapter builds a JSON API for a shopping list, on three pages. This page shows how
Go writes a struct as JSON with the names you choose, and how to read JSON from a
stranger strictly, refusing anything that does not fit. Both run without a server.
Chapter 45a builds the server, and Chapter 45b tests it without starting a server at
all. The next chapter writes the other side: a Go program that calls it.

## Pages for people, data for programs

The server that this chapter builds, in Chapter 45a, has no HTML and no forms. Each route takes JSON, gives JSON,
or both:

| Route | What it does |
|-------|--------------|
| `GET /api/items` | Replies with every item, as a JSON array. `?q=tea` keeps only the items whose name contains `tea`. |
| `GET /api/items/{id}` | Replies with one item. |
| `POST /api/items` | Creates an item from the JSON in the body, and replies with it. |
| `DELETE /api/items/{id}` | Removes an item. |

The method says *what to do*, and the path says *which thing*. `GET` and `POST` on the
same path do different jobs, and `DELETE` is a method you have not used before: it asks
the server to remove something. The paths start with `/api/`, a common habit that keeps
the API apart from any pages the same server might have.

An item in JSON looks like this:

```json
{
  "id": 1,
  "name": "Rice",
  "quantity": 2
}
```

The names are lowercase. In Chapter 44, the JSON used the Go field names, such as
`"Text"`, because the file was only read by your own program. An API is read by other
people's programs, so you pick the names yourself, and keep them the same forever.

## Struct tags

A field must be exported, with a capital letter, for `encoding/json` to see it. A
**struct tag** gives it a different name in JSON. This is
`exercises/45/01-struct-tags.go`, which has no server:

```go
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
```

Output:

    {"id":1,"name":"Rice","quantity":2}
    {"id":2,"name":"Tea","quantity":1,"note":"green"}
    {ID:0 Name:Soap Quantity:0 Note:}
    null
    []

A tag is the text in backticks after the type. It is not code: it is a note that
packages can read, and `encoding/json` reads the part that starts with `json:`. Write it
exactly like this, with no spaces around the colon. A typo such as `json: "id"` gives no
error, and the tag is simply ignored.

- **`json:"id"`** gives the field the name `id` in JSON, both when writing and when
  reading. When reading, upper and lower case do not matter: `"ID"` and `"Id"` fill the
  same field.
- **`,omitempty`** leaves the field out when it holds the zero value, here an empty
  string. The first item has no `note` at all.
- **`json.Marshal`** is `json.MarshalIndent` from Chapter 44 without the line breaks.
  Programs do not need them, but the server in Chapter 45a still indents its replies,
  so that you can read them.
- **`any`** is the interface with no methods, also written `interface{}`. Every type has
  those zero methods, so a parameter of type `any` accepts a value of any type (interfaces
  are in Chapter 29). `json.Marshal` itself takes an `any`.

The third line shows what `json.Unmarshal` does with JSON that does not fit the struct.
`"colour"` has no field, so it is skipped with no error. `id` and `quantity` are missing,
so they keep their zero values. For a file your own program wrote, that is convenient.
For a request from a stranger, it hides mistakes, as the next section shows.

The last two lines are a trap. A slice that was declared and never filled is `nil`, and
JSON shows `nil` as `null`. An empty slice made with `[]item{}` is `[]`. A program that
asks for a list expects a list, even an empty one, and some will break on `null`. So an
API should always send an empty slice, never a `nil` one.

::: try-this
In `exercises/45/01-struct-tags.go`, remove `,omitempty` from the tag of `Note` and run
the program again. Then change `json:"name"` to `json:"Name"`. What changes in the output?
:::

## Reading JSON strictly

A client can send anything: the wrong type, a misspelled field, half an object, or
nothing. A server should refuse all of those with a clear message, instead of saving an
item with a quantity of 0. This is `exercises/45/02-strict-decoding.go`, again with no
server:

```go
type itemInput struct {
	Name     string `json:"name"`
	Quantity int    `json:"quantity"`
}

// decodeInput reads exactly one JSON object with only known fields.
func decodeInput(body io.Reader) (itemInput, error) {
	var input itemInput

	decoder := json.NewDecoder(body)
	decoder.DisallowUnknownFields()

	err := decoder.Decode(&input)
	if err != nil {
		return itemInput{}, err
	}

	// A second Decode must find nothing at all, or there was extra data.
	err = decoder.Decode(&struct{}{})
	if !errors.Is(err, io.EOF) {
		return itemInput{}, errors.New("the body must hold one JSON object only")
	}
	return input, nil
}
```

`main` tries six bodies, each one something a client might send:

```go
bodies := []string{
	`{"name": "Rice", "quantity": 2}`,
	`{"name": "Rice", "quantity": "two"}`,
	`{"name": "Rice", "colour": "white"}`,
	`{"name": "Rice"`,
	``,
	`{"name": "Rice"} {"name": "Tea"}`,
}
```

Output:

    OK: {Name:Rice Quantity:2}
    Error: json: cannot unmarshal string into Go struct field itemInput.quantity of type int
    Error: json: unknown field "colour"
    Error: unexpected EOF
    Error: EOF
    Error: the body must hold one JSON object only

Only the first body gets through. Here is what is new:

- **`io.Reader`** is an interface from the `io` package for anything you can read bytes
  from, a little at a time: an open file, a string through `strings.NewReader`, or the
  body of a request. `decodeInput` does not care which.
- **`json.NewDecoder(body)`** makes a decoder that reads JSON from a reader.
  `json.Unmarshal` needs all the bytes in a slice first. A request body arrives as a
  reader, so a decoder is the natural fit.
- **`decoder.DisallowUnknownFields()`** turns a field with no match in the struct into
  an error. Without it, `{"name": "Rice", "qty": 2}` would be accepted with a quantity
  of 0, and the client would never learn about the typo.
- **`decoder.Decode(&input)`** reads one JSON value and fills `input`, like
  `json.Unmarshal`.
- **The second `Decode`** checks that nothing comes after the object. When the reader
  has nothing left, `Decode` returns `io.EOF` ("end of file"). Anything else, such as a
  second object, is refused. `&struct{}{}` is a pointer to an empty struct, a place to
  decode into that keeps nothing.

The two short errors deserve a word. `unexpected EOF` means the JSON stopped in the
middle. A plain `EOF` from the *first* `Decode` means the body was empty.

Tagged structs for writing and strict decoding for reading are all the JSON that the
server needs. Chapter 45a puts both behind routes.

## Homework

Homework starters are in `exercises/45/homework/`. Each one runs as it is, with a
placeholder. Run them from your `Go` folder.

::: homework
### Problem 1 — Recipes in JSON

Open `exercises/45/homework/05-recipe-json.go`. Give `recipe` struct tags, with `note`
left out when it is empty. A recipe has a slice of ingredients. Write `newRecipe`, which
starts that slice empty and not `nil`, so that a recipe with no ingredients yet shows
`"ingredients": []` and not `null`. Print an omelette and a soup as one JSON array. Then
read the text in `main` with `json.Unmarshal`, and see what happens to `"Minutes"` and to
`"rating"`.

### Problem 2 — A strict order reader

Open `exercises/45/homework/06-strict-order.go`. Write `decodeOrder`, which reads one
order strictly, and `checkOrder`, which refuses an empty product and a quantity outside 1
to 10. For each body in `main`, print `OK: 3 x Tea`, `Invalid JSON:` with the decoder's
error, or `Refused:` with the check's error. Decoding only checks the *shape* of the
JSON. Whether the values make sense is a separate step.
:::

Stuck or done? Open the [homework solutions page](45-json-api-solutions.html).

The chapter continues in [45a. The items API](45a-items-api.html).
