# 45b. Testing handlers

Chapter 45a built the items API and tried it with curl, one request at a time. This
page tests the same handlers with `go test`, with no server running and no network:
`net/http/httptest` makes the request and keeps the reply, and the tests check the
status, the headers and the JSON.

## Testing handlers with httptest

Trying every route with curl after each change gets old fast. Chapter 34 tested
functions with `go test`. A handler is a function too, but it needs a
`http.ResponseWriter` and a `*http.Request`. The package **`net/http/httptest`** makes
both, with no server and no network. This is the top of
`exercises/45/03-items-api/main_test.go`:

```go
// useTempStore gives the handlers an empty store in a temporary folder.
func useTempStore(t *testing.T) {
	s, err := openItemStore(filepath.Join(t.TempDir(), "items.json"))
	if err != nil {
		t.Fatalf("openItemStore: %v", err)
	}
	store = s
}

// send runs one request through the routes and returns what was written.
func send(method string, target string, body string) *httptest.ResponseRecorder {
	request := httptest.NewRequest(method, target, strings.NewReader(body))
	recorder := httptest.NewRecorder()
	routes().ServeHTTP(recorder, request)
	return recorder
}
```

- **`httptest.NewRequest`** makes a request, as if a client had sent it. The body is a
  reader, so `strings.NewReader` turns a string into one.
- **`httptest.NewRecorder`** makes a `ResponseWriter` that writes nothing to a network.
  It keeps what the handler wrote: `Code` holds the status, `Header()` the headers, and
  `Body` the body.
- **`routes().ServeHTTP(recorder, request)`** passes the request to the router, which
  picks the handler from the method and path, exactly as the real server would. A wrong
  pattern is caught by the tests too.
- **`useTempStore`** points the package-level `store` at a new, empty store in
  `t.TempDir()`, from Chapter 34a. Each test starts with no items, and the real
  `items.json` is never touched.

With those two helpers, a test reads like a conversation:

```go
func TestCreateThenGet(t *testing.T) {
	useTempStore(t)

	response := send("POST", "/api/items", `{"name": " Rice ", "quantity": 2}`)
	if response.Code != http.StatusCreated {
		t.Fatalf("POST status = %d, want %d; body %s", response.Code, http.StatusCreated, response.Body)
	}
	if got := response.Header().Get("Location"); got != "/api/items/1" {
		t.Errorf("Location = %q, want /api/items/1", got)
	}

	response = send("GET", "/api/items/1", "")
	if response.Code != http.StatusOK {
		t.Fatalf("GET status = %d, want %d", response.Code, http.StatusOK)
	}
	var got item
	err := json.Unmarshal(response.Body.Bytes(), &got)
	if err != nil {
		t.Fatalf("body is not an item: %v", err)
	}
	want := item{ID: 1, Name: "Rice", Quantity: 2}
	if got != want {
		t.Errorf("got %+v, want %+v", got, want)
	}
}
```

The test decodes the reply into an `item` and compares structs, instead of comparing
text. That way, a change in spacing or field order does not break it. Two structs can be
compared with `==` when all their fields can. The name `" Rice "` has spaces on purpose:
the test also checks that the handler trims them.

Bad input is a table-driven test, with one subtest per body, as in Chapter 34:

```go
tests := []struct {
	name string
	body string
	want int
}{
	{"not JSON", `hello`, http.StatusBadRequest},
	{"unknown field", `{"name": "Rice", "quantity": 2, "colour": "white"}`, http.StatusBadRequest},
	{"empty name", `{"name": "  ", "quantity": 2}`, http.StatusBadRequest},
	{"no quantity", `{"name": "Rice"}`, http.StatusBadRequest},
	{"two objects", `{"name": "Rice", "quantity": 2} {}`, http.StatusBadRequest},
	{"too big", `{"name": "` + strings.Repeat("a", 5000) + `"}`, http.StatusRequestEntityTooLarge},
}
```

Each subtest sends its body, checks the status, and checks that `store.All()` is still
empty: a bad request must not add anything. The other tests check an empty list, a bad
and a missing ID, deleting twice, and that items survive opening the file a second time.

Run them from the server's folder:

```bash
cd exercises/45/03-items-api
go test -v
```

The output starts like this, and ends with the line that counts.

Output:

    === RUN   TestListEmpty
    --- PASS: TestListEmpty (0.00s)
    === RUN   TestCreateThenGet
    --- PASS: TestCreateThenGet (0.00s)
    === RUN   TestCreateRejectsBadInput
    === RUN   TestCreateRejectsBadInput/not_JSON
    ...
    PASS
    ok      itemsapi        0.215s

The times differ from run to run. Go writes the spaces in a subtest's name as `_`.

The tests replace the package-level `store`, which is fine because they run one after
another. A test that called `t.Parallel()` could not share it like this. For a small
server, one package-level variable set up by `main` is fine.

::: try-this
Break the server on purpose: in `handleCreateItem`, change `http.StatusCreated` to
`http.StatusOK`, and run `go test`. Then change the route `"DELETE /api/items/{id}"` to
`"DELETE /api/item/{id}"`. Which tests fail, and what do they say? Put both back.
:::

## Homework

Homework starters are in `exercises/45/homework/`. Each one is a folder with its own
`go.mod`, so `cd` into the folder and use `go run .` and `go test -v`. Each starter runs
as it is: its tests are skipped until you write them.

::: homework
### Problem 1 — Test a counter API

Open the folder `exercises/45/homework/03-test-counter`. The server is finished. In
`main_test.go`, write the three tests: the counter starts at 0, adding 5 and then 3 gives
8, and a table of bad bodies each get status 400 and leave the counter at 0.

### Problem 2 — Test a greeting API

Open the folder `exercises/45/homework/07-test-greeting`. The server is finished:
`GET /api/greet/{name}` replies with `{"greeting": "Hello, Ada!"}`, or with 400 for a name
of more than 20 characters. In `main_test.go`, write three tests. `TestGreet` is a table
with `Ada` and `Ada Lovelace`. A space cannot be written in a request path, so the
target is `/api/greet/Ada%20Lovelace`, and the handler gets the name with the space.
`TestGreetTooLong` decodes the error reply and checks its message. `TestWrongMethod` sends a `POST`, and
checks status 405 and that the `Allow` header lists `GET`.

### Challenge — Update an item

Open the folder `exercises/45/homework/04-update-items`, a copy of the API from Chapter
45a. Add `PUT /api/items/{id}`, which replaces the name and quantity of an item. The body
is the same as for `POST`, and is checked the same way. Reply with 200 and the updated
item, 400 for a bad ID or body, and 404 for an ID with no item. Write the store's
`Update` method, then the handler, then `TestUpdate`.
:::

Stuck or done? Open the [homework solutions page](45b-testing-handlers-solutions.html).

That is the end of Chapter 45. The next chapter, [Chapter 46](46-calling-an-api.html),
writes a Go program that calls this API.
