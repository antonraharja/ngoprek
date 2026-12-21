# 45a. The items API

Chapter 45 turned structs into JSON and read JSON strictly, with no server. This page
puts that behind routes: a shopping list API that keeps its items in a file, picks the
handler by method and path, replies in JSON with the right status code, and refuses a
body that is too big. At the end you try every route with curl.

## The items API

The server is a folder with its own `go.mod`, in
`exercises/45/03-items-api/`, because it has two source files and a test file:

| File | What it holds |
|------|---------------|
| `store.go` | The items, kept in memory and in `items.json`, safe for many requests. |
| `main.go` | The handlers, the routes, and `main`. |
| `main_test.go` | The tests, in Chapter 45b. |

`store.go` puts together what Part 8 and Chapter 44 taught. The items live inside a
struct with a mutex, as in Chapter 38, and every change is saved through a temporary
file, as in Chapter 44:

```go
type item struct {
	ID       int    `json:"id"`
	Name     string `json:"name"`
	Quantity int    `json:"quantity"`
}

// storeFile is what the JSON file holds.
type storeFile struct {
	NextID int    `json:"next_id"`
	Items  []item `json:"items"`
}

// itemStore keeps the items in memory and in a JSON file. Its methods are
// safe to call from many requests at the same time.
type itemStore struct {
	path string

	mu     sync.Mutex // protects the fields below
	items  []item
	nextID int
}
```

Each item gets an **ID**, a number the server chooses, which never changes and is never
used again. `nextID` is the next one to hand out, and it is saved in the file too, so
that a deleted item's ID is not reused after a restart. The methods are:

| Method | What it does |
|--------|--------------|
| `openItemStore(path)` | Loads the file. A missing file means an empty store. |
| `All()` | Returns a copy of every item. |
| `Get(id)` | Returns one item, or `errNotFound`. |
| `Add(name, quantity)` | Gives the item the next ID, saves, and returns it. |
| `Delete(id)` | Removes one item and saves, or returns `errNotFound`. |

`errNotFound` is a sentinel error, made with `errors.New`, as in Chapter 33. The handlers
check for it with `errors.Is`. Here is `Add`:

```go
// Add gives the item the next ID, saves, and returns it with its ID.
func (s *itemStore) Add(name string, quantity int) (item, error) {
	s.mu.Lock()
	defer s.mu.Unlock()

	it := item{ID: s.nextID, Name: name, Quantity: quantity}
	updated := append(slices.Clone(s.items), it)

	err := s.save(updated, s.nextID+1)
	if err != nil {
		return item{}, err
	}
	s.items = updated
	s.nextID++
	return it, nil
}
```

The order matters. `Add` builds the new list in a copy, saves the copy, and only then
replaces the list in memory. If the save fails, the memory still matches the file, and
the client is told that nothing was added. `All` returns a copy for a similar reason: a
handler can look through it after the lock is released, while another request changes
the real list.

The variable is called `it` and not `item`, because `item` is the name of the type.

## Routes with a method and an ID

At the bottom of `main.go`, one function connects every pattern to its handler:

```go
// routes connects every pattern to its handler.
func routes() *http.ServeMux {
	mux := http.NewServeMux()
	mux.HandleFunc("GET /api/items", handleListItems)
	mux.HandleFunc("GET /api/items/{id}", handleGetItem)
	mux.HandleFunc("POST /api/items", handleCreateItem)
	mux.HandleFunc("DELETE /api/items/{id}", handleDeleteItem)
	return mux
}
```

These are the patterns from Chapters 41 and 42: a method, a space, and a path with an
optional wildcard. What is new is the **`http.ServeMux`**, the router. Until now you
called `http.HandleFunc`, which adds a route to a router that the `http` package keeps for
you, and passed `nil` to `http.ListenAndServe` to use it. `http.NewServeMux()` makes a
router of your own, with the same `HandleFunc` method. `main` passes it to the server:

```go
err = http.ListenAndServe("localhost:8080", routes())
```

Why bother? Because the tests can call `routes()` too, and get a fresh router with
exactly the routes the real server has.

`{id}` is a string, like every wildcard. `readID` turns it into a number, and replies by
itself when it cannot:

```go
// readID reads the {id} part of the path. On failure it has already replied.
func readID(w http.ResponseWriter, r *http.Request) (int, bool) {
	id, err := strconv.Atoi(r.PathValue("id"))
	if err != nil {
		writeError(w, http.StatusBadRequest, "the id must be a whole number")
		return 0, false
	}
	return id, true
}
```

It returns a `bool` that says whether it worked, so the handler knows whether to stop.

## Writing JSON replies

Every reply in this API is JSON, errors included. Two small functions take care of that:

```go
// writeJSON sends value as JSON with the given status.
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

// writeError sends {"error": message} with the given status.
func writeError(w http.ResponseWriter, status int, message string) {
	writeJSON(w, status, errorReply{Error: message})
}
```

`errorReply` is a struct with one field, tagged `json:"error"`. `writeJSON` follows the
order from Chapter 41: headers, then status, then body. It turns the value into JSON
*before* it writes anything. If that failed halfway through writing, the client would
already have status 200 and half a reply. Marshaling first means it can still send a
clean 500. The header **`Content-Type: application/json`** tells the client that the
body is JSON. A newline at the end makes the reply look tidy in a terminal.

With these, the list handler is short:

```go
func handleListItems(w http.ResponseWriter, r *http.Request) {
	items := store.All()

	search := strings.ToLower(r.URL.Query().Get("q"))
	if search != "" {
		found := []item{}
		for _, it := range items {
			if strings.Contains(strings.ToLower(it.Name), search) {
				found = append(found, it)
			}
		}
		items = found
	}

	writeJSON(w, http.StatusOK, items)
}
```

`r.URL.Query().Get("q")` is the query string from Chapter 42. `found` starts as
`[]item{}`, not `nil`, so a search with no matches gives `[]`, never `null`.
`openItemStore` starts with `[]item{}` too, for the same reason.

## Reading the request body

`readJSON` is `decodeInput` from Chapter 45, made general and given a size limit:

```go
// readJSON decodes the request body into dst. It allows one JSON value of
// at most maxBodyBytes, with no fields that dst does not have.
func readJSON(w http.ResponseWriter, r *http.Request, dst any) error {
	r.Body = http.MaxBytesReader(w, r.Body, maxBodyBytes)

	decoder := json.NewDecoder(r.Body)
	decoder.DisallowUnknownFields()

	err := decoder.Decode(dst)
	if err != nil {
		return err
	}
	err = decoder.Decode(&struct{}{})
	if !errors.Is(err, io.EOF) {
		return errors.New("the body must hold one JSON object only")
	}
	return nil
}
```

`r.Body` is the body of the request, an `io.Reader`. Nothing stops a client from sending
a gigabyte. **`http.MaxBytesReader`** wraps the body so that reading more than
`maxBodyBytes` (4096 here) fails with an error. An item is a few dozen bytes, so 4 KB is
plenty. `dst` is an `any`, so that one function can fill any struct. The caller passes a
pointer, as for `json.Unmarshal`.

Here is the handler that creates an item:

```go
func handleCreateItem(w http.ResponseWriter, r *http.Request) {
	var input itemInput
	err := readJSON(w, r, &input)
	var tooBig *http.MaxBytesError
	if errors.As(err, &tooBig) {
		writeError(w, http.StatusRequestEntityTooLarge,
			fmt.Sprintf("the body can be at most %d bytes", tooBig.Limit))
		return
	}
	if err != nil {
		writeError(w, http.StatusBadRequest, "invalid JSON: "+err.Error())
		return
	}

	input.Name = strings.TrimSpace(input.Name)
	err = checkInput(input)
	if err != nil {
		writeError(w, http.StatusBadRequest, err.Error())
		return
	}

	it, err := store.Add(input.Name, input.Quantity)
	if err != nil {
		fmt.Println("Save error:", err)
		writeError(w, http.StatusInternalServerError, "the item could not be saved")
		return
	}

	w.Header().Set("Location", fmt.Sprintf("/api/items/%d", it.ID))
	writeJSON(w, http.StatusCreated, it)
}
```

It has four steps, and each one can stop the request:

1. **Decode.** A body that is too big gets status 413. Any other decoding problem gets
   400, with the decoder's message, so the client can see what was wrong.
2. **Check.** `checkInput` refuses an empty name, a name longer than 50 characters, and a
   quantity outside 1 to 1000. Decoding only says the JSON had the right *shape*. Whether
   the values make sense is up to you, as in Chapter 42.
3. **Save.** A failure here is the server's fault, not the client's. The details go to the
   terminal, and the client gets a short message with status 500, as in Chapter 44.
4. **Reply.** Status 201 Created, a **`Location`** header that says where the new item
   lives, and the item itself, now with its ID.

`itemInput` has no `ID` field. The server chooses IDs, so a body with `"id"` in it is an
unknown field and is refused.

**`errors.As`** is from Chapter 33a. `errors.Is` asks "is this error, or anything wrapped inside it,
this *value*?". `errors.As` asks "is it, or anything inside it, of this *type*?", and if
so, it fills your variable with it. `http.MaxBytesReader` gives an error of the type
`*http.MaxBytesError`, which has a `Limit` field. So: declare a variable of that type,
pass a pointer to it, and if `errors.As` returns `true`, the variable holds the error, and
`tooBig.Limit` is 4096. When `err` is `nil`, `errors.As` simply returns `false`.

The delete handler uses `readID`, then `store.Delete`, and replies with
`w.WriteHeader(http.StatusNoContent)`: status 204, which means "it worked, and there is
nothing to send back".

## Status codes for an API

A browser shows a page, whatever its status. A program reads the status first, and decides
what to do from it. So an API must choose its codes carefully:

| Status | Constant | When this API sends it |
|--------|----------|------------------------|
| 200 OK | `http.StatusOK` | A `GET` worked. |
| 201 Created | `http.StatusCreated` | A `POST` created an item. |
| 204 No Content | `http.StatusNoContent` | A `DELETE` worked. There is no body. |
| 400 Bad Request | `http.StatusBadRequest` | The body or the ID is wrong. Sending the same request again will not help. |
| 404 Not Found | `http.StatusNotFound` | No item has that ID, or no route has that path. |
| 405 Method Not Allowed | | The path exists, but not with this method. The router sends it. |
| 413 Request Entity Too Large | `http.StatusRequestEntityTooLarge` | The body is over the limit. |
| 500 Internal Server Error | `http.StatusInternalServerError` | Something failed on the server, such as saving. |

The 4xx codes mean "you, the client, got something wrong". The 5xx codes mean "I, the
server, failed". A client can try a 500 again later. A 400 will fail every time until the
request changes.

## Trying it with curl

Start the server from its folder, since it reads and writes `items.json` in the folder
it runs from:

```bash
cd exercises/45/03-items-api
go run .
```

Open a second terminal in VS Code, with the **+** in the terminal panel. It starts in
your `Go` folder. The `GET` requests work as in Part 9:

Windows:

```bash
curl.exe -i http://localhost:8080/api/items
```

Ubuntu:

```bash
curl -i http://localhost:8080/api/items
```

Output:

    HTTP/1.1 200 OK
    Content-Type: application/json

    []

Sending JSON from PowerShell is harder. PowerShell changes the quotes inside an argument
before `curl.exe` sees them, so `-d '{"name": "Rice"}'` can arrive as broken JSON. Bash on
Ubuntu passes it as typed, but to keep one way that works on both, the bodies are in files,
in `exercises/45/requests/`. `-d "@file"` tells curl to send a file's content as the body. Keep the double quotes around it: in
PowerShell, a word that starts with `@` means something else. `-H` adds a header, here
the `Content-Type`:

Windows:

```bash
curl.exe -i -H "Content-Type: application/json" -d "@exercises/45/requests/rice.json" http://localhost:8080/api/items
```

Ubuntu:

```bash
curl -i -H "Content-Type: application/json" -d "@exercises/45/requests/rice.json" http://localhost:8080/api/items
```

Output:

    HTTP/1.1 201 Created
    Content-Type: application/json
    Location: /api/items/1

    {
      "id": 1,
      "name": "Rice",
      "quantity": 2
    }

`rice.json` holds `{"name": "Rice", "quantity": 2}`. Send `tea.json` and `soap.json` the
same way, and they get the IDs 2 and 3. Then ask for the list, a search, and single items:

Windows:

```bash
curl.exe "http://localhost:8080/api/items?q=tea"
```

Ubuntu:

```bash
curl "http://localhost:8080/api/items?q=tea"
```

Output:

    [
      {
        "id": 2,
        "name": "Green tea",
        "quantity": 1
      }
    ]

Windows:

```bash
curl.exe -i http://localhost:8080/api/items/99
```

Ubuntu:

```bash
curl -i http://localhost:8080/api/items/99
```

Output:

    HTTP/1.1 404 Not Found
    Content-Type: application/json

    {
      "error": "no item has the id 99"
    }

Windows:

```bash
curl.exe -i http://localhost:8080/api/items/abc
```

Ubuntu:

```bash
curl -i http://localhost:8080/api/items/abc
```

Output:

    HTTP/1.1 400 Bad Request
    Content-Type: application/json

    {
      "error": "the id must be a whole number"
    }

The other request files are bad on purpose. Each gets status 400 and a message:

| File | Body | Error |
|------|------|-------|
| `empty-name.json` | `{"name": "   ", "quantity": 2}` | `the name is empty` |
| `quantity-as-text.json` | `{"name": "Rice", "quantity": "two"}` | `invalid JSON: json: cannot unmarshal string into Go struct field itemInput.quantity of type int` |
| `unknown-field.json` | `{"name": "Rice", "qty": 2}` | `invalid JSON: json: unknown field \"qty\"` |

The `\"` in the last one is how JSON writes a `"` inside a string.

`-X DELETE` sends the `DELETE` method. Remove the soap, then try again:

Windows:

```bash
curl.exe -i -X DELETE http://localhost:8080/api/items/3
```

Ubuntu:

```bash
curl -i -X DELETE http://localhost:8080/api/items/3
```

Output:

    HTTP/1.1 204 No Content

Windows:

```bash
curl.exe -i -X DELETE http://localhost:8080/api/items/3
```

Ubuntu:

```bash
curl -i -X DELETE http://localhost:8080/api/items/3
```

Output:

    HTTP/1.1 404 Not Found
    Content-Type: application/json

    {
      "error": "no item has the id 3"
    }

And a method that no route has:

Windows:

```bash
curl.exe -i -X PUT http://localhost:8080/api/items
```

Ubuntu:

```bash
curl -i -X PUT http://localhost:8080/api/items
```

Output:

    HTTP/1.1 405 Method Not Allowed
    Allow: GET, HEAD, POST

    Method Not Allowed

That body is plain text, not JSON, because the router wrote it, not your code. A client
has to be ready for that. The client in Chapter 46 is.

Stop the server with Ctrl+C, and start it again. Rice and green tea are still there, in
`items.json` in the server's folder. The next new item gets the ID 4, not 3, because
`next_id` was saved too. Leave the items in place: Chapter 46 uses them. Go back to your `Go` folder with
`cd ../../..` when you are done.

::: try-this
Write your own request file, `milk.json`, in `exercises/45/requests/`, and send it. Then try a
quantity of `0`, a name of 60 letters, and a body with `"id": 5` in it. Which status and
message does each one get?
:::

## Homework

Homework starters are in `exercises/45/homework/`. Each one runs as it is, with a
placeholder. Run them from your `Go` folder.

::: homework
### Problem 1 — A quotes API

Open `exercises/45/homework/01-quotes-api.go`. Add struct tags so that the JSON names
are `id`, `text` and `author`. Write `writeJSON` and `writeError` as on this page. Then
write the handlers: `GET /api/quotes` replies with every quote, and `GET /api/quotes/{id}`
with one, or with status 400 for an ID that is not a whole number and 404 for an ID with
no quote.

### Problem 2 — A temperature API

Open `exercises/45/homework/02-convert-api.go`. `POST /api/convert` takes
`{"celsius": 21.5}` and replies with `{"celsius": 21.5, "fahrenheit": 70.7}`, rounded to
one decimal place. Decode strictly, with a limit of 1024 bytes. Reply with 400 and an
error for bad JSON, a missing `celsius`, and a temperature below -273.15. A `*float64`
field is `nil` when the field is missing, which tells "missing" apart from `0`.
:::

Stuck or done? Open the [homework solutions page](45a-items-api-solutions.html).

The chapter continues in [45b. Testing handlers](45b-testing-handlers.html).
