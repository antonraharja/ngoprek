# 46a. Many requests and a tested client — Homework solutions

The solutions are in `exercises/46/homework/solutions/`. Problems 1 and 2 are single files,
run from your `Go` folder, and each needs a server running in another terminal, as the
problem says. The challenge is a folder: `cd` into it, then use `go run .` (with the server
running) or `go test -v` (no server needed).

## Problem 1 — Many searches at once

**Problem.** Build search URLs safely, count the results, and run the searches at the same
time.

**How to think about it.** Three separate jobs. `searchURL` is the function from Chapter 46,
unchanged. `countMatches` is a `GET` that decodes a list and returns its length. For the
goroutines, follow `04-check-urls.go`: give each search its own place in `counts` and in
`errs`, so that no two goroutines write the same variable, and no mutex is needed. Since
Go 1.22, each round of the loop has its own `i` and `word`, so each goroutine sees the
right ones.

Start the Chapter 45a items server first, in another terminal.

**Worked solution.**

```go
func searchURL(server string, words string) (string, error) {
	u, err := url.Parse(server)
	if err != nil {
		return "", fmt.Errorf("the server address %q is not valid: %w", server, err)
	}
	u = u.JoinPath("api", "items")

	query := url.Values{}
	query.Set("q", words)
	u.RawQuery = query.Encode()

	return u.String(), nil
}

func countMatches(ctx context.Context, client *http.Client, address string) (int, error) {
	request, err := http.NewRequestWithContext(ctx, "GET", address, nil)
	if err != nil {
		return 0, err
	}

	response, err := client.Do(request)
	if err != nil {
		return 0, err
	}
	defer response.Body.Close()

	if response.StatusCode != http.StatusOK {
		return 0, fmt.Errorf("the server replied %s", response.Status)
	}

	var items []item
	err = json.NewDecoder(response.Body).Decode(&items)
	if err != nil {
		return 0, err
	}
	return len(items), nil
}
```

And in `main`, in place of the loop that ran the searches one after another:

```go
var wg sync.WaitGroup
for i, word := range words {
	wg.Go(func() {
		// Each goroutine writes only its own place in the slices.
		counts[i], errs[i] = searchOne(ctx, client, *server, word)
	})
}
wg.Wait()
```

With the items from Chapter 46, Rice, Green tea and Soap:

```bash
go run exercises/46/homework/solutions/03-many-searches.go
```

Output:

    "rice"          1 found
    "tea"           1 found
    "green tea"     1 found
    "salt & pepper" 0 found
    "SOAP"          1 found

`SOAP` finds `Soap` because the server lowercases both sides. The results come out in the
order of the words, whichever search finished first.

**Common mistakes.**

- Building the address with `server + "/api/items?q=" + words`. In `salt & pepper`, the
  `&` starts a new query parameter, so the server searches for `salt ` only, and the
  spaces are not allowed in a URL at all.
- Using `append` from the goroutines to collect results. That is the shared-slice race
  from Chapter 38, and `go run -race` reports it (on Windows only with a C compiler, as
  Chapter 38 explains).
- Forgetting `wg.Wait()`. `main` prints before the searches finish, so most counts show 0,
  and the race detector reports a data race.

## Problem 2 — A quotes client type

**Problem.** Write a small client type for the quotes server, with one method that holds
the steps and two methods that use it.

**How to think about it.** This is `do` from `05-items-client`, made smaller. The quotes
server has only `GET` routes and sends no body you need on an error, so `getJSON` takes
just a path and a place to decode into. It makes the request from `c.baseURL` and the
path, sends it with `c.httpClient`, closes the body, checks for 200 and decodes. `output`
has the type `any`, so `List` passes a pointer to a slice and `Get` a pointer to one
quote, and `Decode` fills whichever it gets. The wrapping, `list quotes` or `get quote N`,
belongs in `List` and `Get`, because only they know what the user asked for.

Stop the items server if it is running, and start the quotes server in another terminal:

```bash
go run exercises/45/homework/solutions/01-quotes-api.go
```

**Worked solution.**

```go
// getJSON sends a GET for path and decodes a 200 reply into output.
func (c *quoteClient) getJSON(ctx context.Context, path string, output any) error {
	request, err := http.NewRequestWithContext(ctx, "GET", c.baseURL+path, nil)
	if err != nil {
		return err
	}

	response, err := c.httpClient.Do(request)
	if err != nil {
		return err
	}
	defer response.Body.Close()

	if response.StatusCode != http.StatusOK {
		return fmt.Errorf("the server replied %s", response.Status)
	}

	err = json.NewDecoder(response.Body).Decode(output)
	if err != nil {
		return fmt.Errorf("the reply is not valid JSON: %w", err)
	}
	return nil
}

// List returns every quote.
func (c *quoteClient) List(ctx context.Context) ([]quote, error) {
	var quotes []quote
	err := c.getJSON(ctx, "/api/quotes", &quotes)
	if err != nil {
		return nil, fmt.Errorf("list quotes: %w", err)
	}
	return quotes, nil
}

// Get returns the quote with this ID.
func (c *quoteClient) Get(ctx context.Context, id int) (quote, error) {
	var q quote
	err := c.getJSON(ctx, fmt.Sprintf("/api/quotes/%d", id), &q)
	if err != nil {
		return quote{}, fmt.Errorf("get quote %d: %w", id, err)
	}
	return q, nil
}
```

```bash
go run exercises/46/homework/solutions/05-quote-client-type.go
```

Output:

    Quotes: 3
    2: "Errors are values." - Rob Pike
    Error: get quote 9: the server replied 404 Not Found

Quote 9 does not exist, so `main` prints the error and goes on.

**Common mistakes.**

- Passing `quotes` instead of `&quotes` to `getJSON`. The code compiles, since any value
  fits in an `any`, but `Decode` cannot fill a value that is not a pointer, and the run
  stops with `list quotes: the reply is not valid JSON: json: Unmarshal(non-pointer []main.quote)`.
- Making a new `http.Client` inside `getJSON`. It works, but every request then gets a client
  of its own, and the timeout set in `newQuoteClient` is not the one used.
- Wrapping the error in `getJSON` with `get quote`. A failed `List` would then say
  `get quote`, which is not what the user asked for.

## Challenge — One item, tested

**Problem.** Add `Get` to the client, a `get` command, and tests against a fake server.

**How to think about it.** With `do` in place, `Get` is `List` with a path that holds the
ID, like `Delete`, and an `item` to decode into. The `get` command copies `delete`: check
that there is exactly one argument, turn it into a number, call the client. For the tests,
copy `TestList` and `TestErrorReplies`. The fake server in `TestGet` checks the method and
path it was sent, so that a wrong path in `Get` fails the test. `TestGetNotFound` checks
that the server's message survives the trip into an `*apiError`.

**Worked solution.** In `client.go`:

```go
// Get returns the item with this ID.
func (c *apiClient) Get(ctx context.Context, id int) (item, error) {
	var it item
	path := fmt.Sprintf("/api/items/%d", id)
	err := c.do(ctx, "GET", path, nil, http.StatusOK, &it)
	if err != nil {
		return item{}, fmt.Errorf("get item %d: %w", id, err)
	}
	return it, nil
}
```

In `run`, in `main.go`:

```go
case "get":
	if len(args) != 2 {
		return errUsage
	}
	id, err := strconv.Atoi(args[1])
	if err != nil {
		return fmt.Errorf("the id %q is not a whole number", args[1])
	}
	it, err := client.Get(ctx, id)
	if err != nil {
		return err
	}
	fmt.Printf("%d: %s, quantity %d\n", it.ID, it.Name, it.Quantity)
	return nil
```

In `client_test.go`:

```go
func TestGet(t *testing.T) {
	server := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		if r.Method != "GET" || r.URL.Path != "/api/items/4" {
			t.Errorf("got %s %s, want GET /api/items/4", r.Method, r.URL.Path)
		}
		w.Header().Set("Content-Type", "application/json")
		fmt.Fprintln(w, `{"id": 4, "name": "Soap", "quantity": 3}`)
	}))
	defer server.Close()

	got, err := newAPIClient(server.URL).Get(context.Background(), 4)
	if err != nil {
		t.Fatalf("Get: %v", err)
	}
	want := item{ID: 4, Name: "Soap", Quantity: 3}
	if got != want {
		t.Errorf("got %+v, want %+v", got, want)
	}
}

func TestGetNotFound(t *testing.T) {
	server := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		w.Header().Set("Content-Type", "application/json")
		w.WriteHeader(http.StatusNotFound)
		fmt.Fprintln(w, `{"error": "no item has the id 9"}`)
	}))
	defer server.Close()

	_, err := newAPIClient(server.URL).Get(context.Background(), 9)

	var replyErr *apiError
	if !errors.As(err, &replyErr) {
		t.Fatalf("error = %v, want an *apiError", err)
	}
	if replyErr.Status != http.StatusNotFound {
		t.Errorf("Status = %d, want %d", replyErr.Status, http.StatusNotFound)
	}
	want := "no item has the id 9"
	if replyErr.Message != want {
		t.Errorf("Message = %q, want %q", replyErr.Message, want)
	}
}
```

With the Chapter 45a server running:

```bash
go run . get 4
```

Output:

    4: Soap, quantity 3

```bash
go run . get 9
```

Output:

    Error: get item 9: the server replied 404: no item has the id 9
    exit status 1

`go test -v` passes all the tests, with or without the server running.

**Common mistakes.**

- In the fake server, calling `w.WriteHeader` after `fmt.Fprintln`. The status is then
  already 200, the client decodes the error JSON as an item, and `TestGetNotFound` fails
  with `want an *apiError`. Headers, then status, then body, as in Chapter 41.
- Writing `t.Fatalf` inside the fake server's handler. The handler runs in another
  goroutine, and `t.Fatalf` may only be called from the test's own goroutine. Use
  `t.Errorf` there.

## Done?

Your programs can now call an API: with a timeout, a safe URL, JSON in both directions,
the status checked, the server's message passed on, several requests at once, and tests
that need no real server. The next chapter, [Chapter 47 — Logging and
settings](47-logging-config-shipping.html), gets a program ready to run for real: log
lines instead of `fmt.Println`, settings from outside the code, and one program file to
hand to someone else.
