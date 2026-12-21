# 45b. Testing handlers — Homework solutions

The solutions are in `exercises/45/homework/solutions/`. Each one is a folder: `cd` into
the folder, then use `go run .` or `go test -v`.

## Problem 1 — Test a counter API

**Problem.** Write tests for a finished server with `httptest`.

**How to think about it.** The `send` helper is given, so each test is: reset the counter,
send requests, check what came back. Every reply is `{"value": N}`, so a second helper that
decodes it saves repeating the same five lines in every test. Compare the decoded number,
not the text: the server indents its JSON, and a test that compares strings breaks when
the spacing changes. For bad input, a table with one row per body, as in the chapter.
Each subtest resets the counter, so that one row cannot affect the next.

**Worked solution.**

```go
// readValue decodes a {"value": N} body, and stops the test if it cannot.
func readValue(t *testing.T, response *httptest.ResponseRecorder) int {
	t.Helper()
	var reply valueReply
	err := json.Unmarshal(response.Body.Bytes(), &reply)
	if err != nil {
		t.Fatalf("the body %q is not a value: %v", response.Body, err)
	}
	return reply.Value
}

func TestGetStartsAtZero(t *testing.T) {
	count = &counter{}

	response := send("GET", "/api/counter", "")

	if response.Code != http.StatusOK {
		t.Fatalf("status = %d, want %d", response.Code, http.StatusOK)
	}
	if got := response.Header().Get("Content-Type"); got != "application/json" {
		t.Errorf("Content-Type = %q, want application/json", got)
	}
	if got := readValue(t, response); got != 0 {
		t.Errorf("value = %d, want 0", got)
	}
}

func TestAddThenGet(t *testing.T) {
	count = &counter{}

	response := send("POST", "/api/counter/add", `{"by": 5}`)
	if response.Code != http.StatusOK {
		t.Fatalf("first add: status = %d, want %d", response.Code, http.StatusOK)
	}
	if got := readValue(t, response); got != 5 {
		t.Errorf("first add: value = %d, want 5", got)
	}

	send("POST", "/api/counter/add", `{"by": 3}`)

	response = send("GET", "/api/counter", "")
	if got := readValue(t, response); got != 8 {
		t.Errorf("value = %d, want 8", got)
	}
}

func TestAddRejectsBadInput(t *testing.T) {
	tests := []struct {
		name string
		body string
	}{
		{"not JSON", `hello`},
		{"unknown field", `{"by": 5, "times": 2}`},
		{"zero", `{"by": 0}`},
		{"too big", `{"by": 101}`},
		{"text", `{"by": "five"}`},
		{"empty body", ``},
	}

	for _, test := range tests {
		t.Run(test.name, func(t *testing.T) {
			count = &counter{}

			response := send("POST", "/api/counter/add", test.body)
			if response.Code != http.StatusBadRequest {
				t.Errorf("status = %d, want %d", response.Code, http.StatusBadRequest)
			}
			if count.Value() != 0 {
				t.Errorf("the counter changed to %d", count.Value())
			}
		})
	}
}
```

`go test -v` ends with these lines.

Output:

    PASS
    ok      countertest     0.180s

**`t.Helper()`** marks `readValue` as a helper. When its `t.Fatalf` fails, Go reports the
line in the *test* that called `readValue`, not the line inside the helper, which is the
line you want to see.

To check that the tests really test something, break the server: change `input.By < 1` to
`input.By < 0` in `handleAdd`. The `zero` subtest must now fail.

**Common mistakes.**

- Not resetting `count` at the start of each test. `TestAddThenGet` then depends on what
  earlier tests added, and the result changes if you run it alone with
  `go test -run TestAddThenGet`.
- Comparing the body with `{"value":8}`. The server indents its JSON, so the text is
  different and the test fails, although the server is right.
- Checking only the status for bad input. The counter could still have changed, and that
  is the bug that matters most.

## Problem 2 — Test a greeting API

**Problem.** Test a finished server: a good reply, an error reply, and a method that no
route has.

**How to think about it.** The `send` helper is given, so each test is: send one
request, then check what came back. For a good reply, check the status first, and stop
with `t.Fatalf` if it is wrong, since the body of a failed request is not a greeting.
Then decode the body into `greetingReply` and compare the field. Two names with the
same steps make a table. The error reply is decoded the same way, into `errorReply`.
The 405 comes from the router, not from your handler, so it is a check that the route
was written with `GET`. Its body is plain text, so the test checks only the status and
the `Allow` header. That header holds `GET, HEAD`: a `GET` route also answers `HEAD`.
`strings.Contains` checks for `GET` without depending on the rest.

**Worked solution.**

```go
func TestGreet(t *testing.T) {
	tests := []struct {
		name   string
		target string
		want   string
	}{
		{"one word", "/api/greet/Ada", "Hello, Ada!"},
		{"with a space", "/api/greet/Ada%20Lovelace", "Hello, Ada Lovelace!"},
	}

	for _, test := range tests {
		t.Run(test.name, func(t *testing.T) {
			response := send("GET", test.target, "")
			if response.Code != http.StatusOK {
				t.Fatalf("status = %d, want %d", response.Code, http.StatusOK)
			}

			var reply greetingReply
			err := json.Unmarshal(response.Body.Bytes(), &reply)
			if err != nil {
				t.Fatalf("the body %q is not a greeting: %v", response.Body, err)
			}
			if reply.Greeting != test.want {
				t.Errorf("greeting = %q, want %q", reply.Greeting, test.want)
			}
		})
	}
}

func TestGreetTooLong(t *testing.T) {
	response := send("GET", "/api/greet/"+strings.Repeat("a", 21), "")
	if response.Code != http.StatusBadRequest {
		t.Fatalf("status = %d, want %d", response.Code, http.StatusBadRequest)
	}

	var reply errorReply
	err := json.Unmarshal(response.Body.Bytes(), &reply)
	if err != nil {
		t.Fatalf("the body %q is not an error reply: %v", response.Body, err)
	}
	want := "the name can be at most 20 characters"
	if reply.Error != want {
		t.Errorf("error = %q, want %q", reply.Error, want)
	}
}

func TestWrongMethod(t *testing.T) {
	response := send("POST", "/api/greet/Ada", "")
	if response.Code != http.StatusMethodNotAllowed {
		t.Fatalf("status = %d, want %d", response.Code, http.StatusMethodNotAllowed)
	}
	if got := response.Header().Get("Allow"); !strings.Contains(got, "GET") {
		t.Errorf("Allow = %q, want it to list GET", got)
	}
}
```

`go test -v` gives this.

Output:

    === RUN   TestGreet
    === RUN   TestGreet/one_word
    === RUN   TestGreet/with_a_space
    --- PASS: TestGreet (0.00s)
        --- PASS: TestGreet/one_word (0.00s)
        --- PASS: TestGreet/with_a_space (0.00s)
    === RUN   TestGreetTooLong
    --- PASS: TestGreetTooLong (0.00s)
    === RUN   TestWrongMethod
    --- PASS: TestWrongMethod (0.00s)
    PASS
    ok      greetingtest    0.002s

The time on the last line differs from run to run.

**Common mistakes.**

- Writing the target as `"/api/greet/Ada Lovelace"`. A request line cannot hold a space,
  and `httptest.NewRequest` stops the test with
  `panic: invalid NewRequest arguments; malformed HTTP version "Lovelace HTTP/1.0"`.
- Checking `Allow` with `==` and `"GET"`. The header is `GET, HEAD`, so the test fails,
  although the server is right.
- Comparing the body with a string such as `{"greeting":"Hello, Ada!"}`. The server
  indents its JSON, so the text is different. Decode it and compare the field.

## Challenge — Update an item

**Problem.** Add `PUT /api/items/{id}` to the items API, with a store method, a handler and
tests.

**How to think about it.** Start at the bottom, in the store, as the starter suggests.
`Update` is `Delete` with a different change: find the index, make a copy, change the copy,
save it, and only then replace the list in memory. Changing `s.items` before saving would
leave memory and file out of step if the save failed. The handler joins two handlers you
already have: it reads the ID like `handleGetItem`, and reads and checks the body like
`handleCreateItem`. Read the ID first, so that a bad ID is refused before the body is
read. The reply is 200, not 201, because nothing new was created.

**Worked solution.** In `store.go`:

```go
func (s *itemStore) Update(id int, name string, quantity int) (item, error) {
	s.mu.Lock()
	defer s.mu.Unlock()

	index := -1
	for i, it := range s.items {
		if it.ID == id {
			index = i
		}
	}
	if index == -1 {
		return item{}, errNotFound
	}

	updated := slices.Clone(s.items)
	updated[index].Name = name
	updated[index].Quantity = quantity

	err := s.save(updated, s.nextID)
	if err != nil {
		return item{}, err
	}
	s.items = updated
	return updated[index], nil
}
```

In `main.go`:

```go
func handleUpdateItem(w http.ResponseWriter, r *http.Request) {
	id, ok := readID(w, r)
	if !ok {
		return
	}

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

	updated, err := store.Update(id, input.Name, input.Quantity)
	if errors.Is(err, errNotFound) {
		writeError(w, http.StatusNotFound, fmt.Sprintf("no item has the id %d", id))
		return
	}
	if err != nil {
		fmt.Println("Save error:", err)
		writeError(w, http.StatusInternalServerError, "the item could not be saved")
		return
	}
	writeJSON(w, http.StatusOK, updated)
}
```

In `main_test.go`, one test for success, and a table for the ways it can fail. Each row
starts with one item, sends a bad `PUT`, and checks that the item did not change:

```go
func TestUpdate(t *testing.T) {
	useTempStore(t)
	send("POST", "/api/items", `{"name": "Rice", "quantity": 2}`)

	response := send("PUT", "/api/items/1", `{"name": "Brown rice", "quantity": 5}`)
	if response.Code != http.StatusOK {
		t.Fatalf("PUT status = %d, want %d; body %s", response.Code, http.StatusOK, response.Body)
	}

	got, err := store.Get(1)
	if err != nil {
		t.Fatalf("Get: %v", err)
	}
	want := item{ID: 1, Name: "Brown rice", Quantity: 5}
	if got != want {
		t.Errorf("after PUT, item = %+v, want %+v", got, want)
	}
}

func TestUpdateRejects(t *testing.T) {
	tests := []struct {
		name   string
		target string
		body   string
		want   int
	}{
		{"no such item", "/api/items/9", `{"name": "Tea", "quantity": 1}`, http.StatusNotFound},
		{"bad id", "/api/items/abc", `{"name": "Tea", "quantity": 1}`, http.StatusBadRequest},
		{"empty name", "/api/items/1", `{"name": "", "quantity": 1}`, http.StatusBadRequest},
		{"unknown field", "/api/items/1", `{"name": "Tea", "quantity": 1, "id": 5}`, http.StatusBadRequest},
	}

	for _, test := range tests {
		t.Run(test.name, func(t *testing.T) {
			useTempStore(t)
			send("POST", "/api/items", `{"name": "Rice", "quantity": 2}`)

			response := send("PUT", test.target, test.body)
			if response.Code != test.want {
				t.Errorf("status = %d, want %d; body %s", response.Code, test.want, response.Body)
			}
			got, err := store.Get(1)
			if err != nil || got.Name != "Rice" {
				t.Errorf("the item changed to %+v", got)
			}
		})
	}
}
```

`TestUpdate` checks the store, not only the reply: a handler could send back the right
JSON without saving anything. The `unknown field` row shows that a client cannot change
an ID by sending one, because `itemInput` has no `ID` field.

**Common mistakes.**

- Changing the item in a `for _, it := range s.items` loop with `it.Name = name`. `it` is
  a copy, as in Chapter 22, so the list does not change, and the reply still shows the old
  name.
- Changing `s.items` directly and saving afterwards. If the save fails, the client gets
  500, but the change is still in memory, and the next `GET` shows it.
- Forgetting the route. The handler compiles, but every `PUT` gets 405 from the router.
- Replying 201 Created. Nothing was created, so the right code is 200.

## Done?

You can now build a JSON API: tagged structs, strict decoding, routes by method and path,
the right status codes, and tests that need no running server. The next chapter,
[Chapter 46 — Calling an API](46-calling-an-api.html), writes Go programs that talk to it.
