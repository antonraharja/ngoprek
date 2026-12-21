# 46a. Many requests and a tested client

Chapter 46 sent one request at a time, with the same five steps every time: make the
request, send it, close the body, check the status, decode. This page sends many requests
at once with goroutines, gathers the five steps into a client type, and tests that client
against a fake server, so the tests need no real one.

The examples use the items API from Chapter 45a, as before. Start it in its own terminal if
it is not still running:

```bash
cd exercises/45/03-items-api
go run .
```

## Many requests at once

A request spends almost all its time waiting for the network. Waiting is something
goroutines are good at, as Part 8 showed. This is `exercises/46/04-check-urls.go`, which
asks for several URLs at the same time and reports how each went:

```go
func check(client *http.Client, url string) result {
	start := time.Now()

	response, err := client.Get(url)
	if err != nil {
		return result{url: url, err: err, elapsed: time.Since(start)}
	}
	defer response.Body.Close()

	return result{url: url, status: response.Status, elapsed: time.Since(start)}
}
```

`client.Get(url)` is a shortcut for a `GET` with no context, using *your* client and its
timeout. `main` starts one goroutine per URL with `wg.Go`, from Chapter 36. Each one
writes only its own place in the `results` slice, so no mutex is needed, and the results
come out in the order of the URLs, whichever finished first:

```go
client := &http.Client{Timeout: 5 * time.Second}
results := make([]result, len(urls))

start := time.Now()
var wg sync.WaitGroup
for i, url := range urls {
	wg.Go(func() {
		// Each goroutine writes only its own place in the slice.
		results[i] = check(client, url)
	})
}
wg.Wait()
```

With no arguments, it checks five URLs on your own computer:

```bash
go run exercises/46/04-check-urls.go
```

The times differ on every run, and on your computer they can be much longer.

Output:

    200 OK           http://localhost:8080/api/items (2ms)
    200 OK           http://localhost:8080/api/items/1 (2ms)
    404 Not Found    http://localhost:8080/api/items/999 (2ms)
    404 Not Found    http://localhost:8080/nothing (2ms)
    FAILED http://localhost:9999/
           Get "http://localhost:9999/": dial tcp [::1]:9999: connectex: No connection could be made because the target machine actively refused it.
    All done in 2.03s

Nothing listens on port 9999, so that request fails. On Windows, a refused connection can
take about two seconds to be reported, and the whole run takes about as long as that one
slow request, not the sum of all five. On Ubuntu, the error ends with
`connect: connection refused` and comes back at once, so the run takes a few milliseconds. One after another, slow URLs would add up.

You can also pass your own URLs, such as `https://go.dev`, if you are online. A program
that checks hundreds of URLs should not start hundreds of requests at once: use the worker
pool from Chapter 38 to limit how many run at the same time.

## A client type

The functions in Chapter 46 repeat the same steps, with the server address and the client
passed in every time. `exercises/46/05-items-client/` is a folder with its own `go.mod`,
and gathers all of it into one type, in `client.go`:

```go
// apiClient talks to the items server at baseURL.
type apiClient struct {
	baseURL    string
	httpClient *http.Client
}

func newAPIClient(baseURL string) *apiClient {
	return &apiClient{
		baseURL:    strings.TrimSuffix(baseURL, "/"),
		httpClient: &http.Client{Timeout: 10 * time.Second},
	}
}
```

One method, `do`, holds the five steps from Chapter 46 once. It takes the method and path, an input to
send as JSON (or `nil` for none), the status it expects, and a pointer to decode the reply
into (or `nil`):

```go
func (c *apiClient) do(ctx context.Context, method string, path string, input any, want int, output any) error {
	var body io.Reader
	if input != nil {
		data, err := json.Marshal(input)
		if err != nil {
			return err
		}
		body = bytes.NewReader(data)
	}

	request, err := http.NewRequestWithContext(ctx, method, c.baseURL+path, body)
	if err != nil {
		return err
	}
	if input != nil {
		request.Header.Set("Content-Type", "application/json")
	}

	response, err := c.httpClient.Do(request)
	if err != nil {
		return err
	}
	defer response.Body.Close()

	if response.StatusCode != want {
		var reply errorReply
		err := json.NewDecoder(response.Body).Decode(&reply)
		if err != nil || reply.Error == "" {
			return &apiError{Status: response.StatusCode, Message: http.StatusText(response.StatusCode)}
		}
		return &apiError{Status: response.StatusCode, Message: reply.Error}
	}

	if output != nil {
		err = json.NewDecoder(response.Body).Decode(output)
		if err != nil {
			return fmt.Errorf("the reply is not valid JSON: %w", err)
		}
	}
	return nil
}
```

`body` is declared as an `io.Reader` and left `nil` when there is no input, so that a
`GET` sends no body. Each public method is now a few lines, and says only what is special
about it:

```go
// List returns every item.
func (c *apiClient) List(ctx context.Context) ([]item, error) {
	var items []item
	err := c.do(ctx, "GET", "/api/items", nil, http.StatusOK, &items)
	if err != nil {
		return nil, fmt.Errorf("list items: %w", err)
	}
	return items, nil
}

// Delete removes the item with this ID.
func (c *apiClient) Delete(ctx context.Context, id int) error {
	path := fmt.Sprintf("/api/items/%d", id)
	err := c.do(ctx, "DELETE", path, nil, http.StatusNoContent, nil)
	if err != nil {
		return fmt.Errorf("delete item %d: %w", id, err)
	}
	return nil
}
```

`Add` is the same, with `"POST"`, an `itemInput`, and `http.StatusCreated`. `main.go`
turns the client into a command-line tool with three commands, `list`, `add` and
`delete`, in the style of Chapter 32. Its context comes from `signal.NotifyContext`, as in
Chapter 39a, so Ctrl+C cancels a request that is still waiting. Run it from its folder:

```bash
cd exercises/46/05-items-client
go run . list
```

Output:

      1  Rice                   2
      2  Green tea              1
      4  Soap                   3

```bash
go run . delete 9
```

Output:

    Error: delete item 9: the server replied 404: no item has the id 9
    exit status 1

```bash
go run . add Milk
```

Output:

    Usage:
      go run . [-server URL] list
      go run . [-server URL] add NAME QUANTITY
      go run . [-server URL] delete ID
      -server string
            address of the items server (default "http://localhost:8080")
    exit status 2

The server's own message reaches the user, wrapped with what the client was doing.

## Testing a client with httptest.NewServer

To test a client, you need a server, and the real one is not a good choice: its data
changes, and it might not be running. Chapter 45b used `httptest.NewRecorder` to test
handlers without a network. For a client, **`httptest.NewServer`** does the opposite: it
starts a real server, on a free port of your own computer, with a handler you write in the
test. This is part of `exercises/46/05-items-client/client_test.go`:

```go
func TestList(t *testing.T) {
	server := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		if r.Method != "GET" || r.URL.Path != "/api/items" {
			t.Errorf("got %s %s, want GET /api/items", r.Method, r.URL.Path)
		}
		w.Header().Set("Content-Type", "application/json")
		fmt.Fprintln(w, `[{"id": 1, "name": "Rice", "quantity": 2}, {"id": 4, "name": "Tea", "quantity": 1}]`)
	}))
	defer server.Close()

	items, err := newAPIClient(server.URL).List(context.Background())
	if err != nil {
		t.Fatalf("List: %v", err)
	}
	want := []item{{ID: 1, Name: "Rice", Quantity: 2}, {ID: 4, Name: "Tea", Quantity: 1}}
	if len(items) != len(want) {
		t.Fatalf("got %d items, want %d", len(items), len(want))
	}
	for i := range want {
		if items[i] != want[i] {
			t.Errorf("item %d = %+v, want %+v", i, items[i], want[i])
		}
	}
}
```

- **`http.HandlerFunc(...)`** turns a function literal into a handler. The fake server
  has one handler for every path, and that handler checks that the client asked for the
  right method and path.
- **`server.URL`** is the fake server's address, such as `http://127.0.0.1:52817`. The
  port is different each time, which is why the client takes its address as a parameter
  instead of having `localhost:8080` written into it.
- **`defer server.Close()`** stops the server at the end of the test.

The fake server can also misbehave on purpose, which is hard to arrange with a real one.
`TestErrorReplies` is a table of error replies: a JSON error with 400, one with 404, and
plain text with 500. Each one must come back as an `*apiError` with the right status and
message. `TestBadJSONReply` sends HTML where JSON was expected. And `TestTimeout` makes the
server slower than the client is willing to wait:

```go
func TestTimeout(t *testing.T) {
	server := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		time.Sleep(500 * time.Millisecond)
		fmt.Fprintln(w, "[]")
	}))
	defer server.Close()

	client := newAPIClient(server.URL)
	client.httpClient.Timeout = 50 * time.Millisecond

	_, err := client.List(context.Background())
	if !errors.Is(err, context.DeadlineExceeded) {
		t.Errorf("error = %v, want a timeout", err)
	}
}
```

The test is in the same package, so it can change the unexported `httpClient` field and
shorten the timeout to 50 milliseconds. A timeout error from `http.Client` matches
`context.DeadlineExceeded`, the same error a context from Chapter 39a gives when its time is
up, so `errors.Is` finds it through all the wrapping.

Run the tests from the folder. The server from Chapter 45a does not need to be running:

```bash
go test -v
```

Every test passes. `TestTimeout` takes about half a second, not 50 milliseconds:
`server.Close` waits for the sleeping handler to finish before it returns.

::: try-this
In `exercises/46/05-items-client/client_test.go`, make the fake server in
`TestAddSendsJSON` reply with `http.StatusOK` instead of `http.StatusCreated`, and run the
tests. What does the failure say? Then, in `client.go`, change the check in `do` from
`response.StatusCode != want` to `response.StatusCode < 200 || response.StatusCode > 299`,
and run them again. Which is better: a strict client or a relaxed one? Put both back.
:::

## Homework

Homework starters are in `exercises/46/homework/`. Each one runs as it is, with a
placeholder. Problem 1 and the challenge use the items API from Chapter 45a. Problem 2 talks
to the quotes server from homework 45a: stop the items server with Ctrl+C first, since both
use port 8080, and start `exercises/45/homework/solutions/01-quotes-api.go` in another
terminal.

::: homework
### Problem 1 — Many searches at once

Open `exercises/46/homework/03-many-searches.go`. Write `searchURL` with `url.Values`, as in Chapter 46, and
`countMatches`, which returns how many items a search found. Then change the loop in
`main` so that the five searches run at the same time, one goroutine each.

### Problem 2 — A quotes client type

Open `exercises/46/homework/05-quote-client-type.go`. The `quoteClient` type and
`newQuoteClient` are written for you. Write one method, `getJSON`, that sends a `GET` for a
path, checks for status 200 and decodes the reply. Then write `List` and `Get` with it, a
few lines each. `main` is finished: it prints how many quotes there are, then asks for
quote 2 and quote 9.

### Challenge — One item, tested

Open the folder `exercises/46/homework/04-get-item`, a copy of the client from this page. Add a
`Get` method to the client, a `get ID` command that prints a line such as
`4: Soap, quantity 3`, and two
tests with `httptest.NewServer`: one where the fake server sends an item, and one where it
replies 404 with an error message.
:::

Stuck or done? Open the [homework solutions page](46a-tested-client-solutions.html).

That is the end of Chapter 46. The next chapter is [Chapter 47 — Logging and settings](47-logging-config-shipping.html).
