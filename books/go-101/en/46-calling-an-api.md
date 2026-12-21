# 46. Calling an API

The last chapter built a server that speaks JSON, and you talked to it with curl.
This chapter writes the other side in Go: programs that send requests, read the replies,
and cope when things go wrong. The server is slow, the server is down, the server says
no. A good client handles all three. This page sends one request at a time: a list, a
search with a safe URL, and a new item as JSON, with the server's error messages passed on.
Chapter 46a sends many requests at once, gathers the steps into a client type, and tests it
with a fake server.

Every example talks to the items API from Chapter 45a, so start it first, in its own
terminal, and leave it running:

```bash
cd exercises/45/03-items-api
go run .
```

Then open a second terminal, which starts in your `Go` folder, and run the examples there. The
outputs below assume the two items left at the end of Chapter 45a: Rice, with ID 1, and
Green tea, with ID 2. If you added more, such as the milk from the Try this in Chapter 45a,
you will see more, and new items get higher IDs than the ones shown here.

## A client with a time limit

The `net/http` package has a client as well as a server. **`http.Client`** is a struct,
and one setting matters more than the others:

```go
client := &http.Client{Timeout: 10 * time.Second}
```

`Timeout` is the most time one request may take, from sending it to reading the end of
the reply. If the server takes longer, the request fails with an error.

There is also a ready-made client, `http.DefaultClient`, and shortcuts such as
`http.Get(url)` that use it. Its `Timeout` is 0, which means **no limit at all**. A
server that accepts the connection and then never answers would keep your program
waiting forever. So make your own client with a timeout, once, and use it for every
request. One client can be used by many goroutines at the same time.

## Asking for a list

This is `exercises/46/01-list-items.go`:

```go
// item has only the fields this program uses. The server also sends "id",
// and the decoder skips it.
type item struct {
	Name     string `json:"name"`
	Quantity int    `json:"quantity"`
}

func listItems(ctx context.Context, client *http.Client, server string) ([]item, error) {
	request, err := http.NewRequestWithContext(ctx, "GET", server+"/api/items", nil)
	if err != nil {
		return nil, fmt.Errorf("list items: %w", err)
	}

	response, err := client.Do(request)
	if err != nil {
		return nil, fmt.Errorf("list items: %w", err)
	}
	defer response.Body.Close()

	if response.StatusCode != http.StatusOK {
		return nil, fmt.Errorf("list items: the server replied %s", response.Status)
	}

	var items []item
	err = json.NewDecoder(response.Body).Decode(&items)
	if err != nil {
		return nil, fmt.Errorf("list items: %w", err)
	}
	return items, nil
}
```

`main` reads a `-server` flag, as in Chapter 32, makes the client, and prints the items:

```go
client := &http.Client{Timeout: 10 * time.Second}

items, err := listItems(context.Background(), client, *server)
if err != nil {
	fmt.Fprintln(os.Stderr, "Error:", err)
	os.Exit(1)
}

fmt.Println("Items:", len(items))
for _, it := range items {
	fmt.Printf("  %-12s %3d\n", it.Name, it.Quantity)
}
```

Output:

    Items: 2
      Rice           2
      Green tea      1

`listItems` has five steps, and every client function in this chapter follows them:

1. **Make the request.** `http.NewRequestWithContext` takes a context, the method, the
   URL, and a body. A `GET` has no body, so the body is `nil`. The context is the one
   from Chapter 39a: cancel it, and the request stops. `context.Background()` is a context
   that is never cancelled, so only the client's timeout applies here.
2. **Send it.** `client.Do(request)` sends the request and waits for the reply. It
   returns an error only when there is no reply at all: the server is down, the address
   is wrong, or the time ran out.
3. **Close the body.** `response.Body` is a reader, like `r.Body` on the server. It holds
   a network connection open until it is closed. `defer response.Body.Close()` comes
   right after the error check, like `defer f.Close()` in Chapter 31.
4. **Check the status.** A 404 or a 500 is *not* an error for `client.Do`: the server did
   reply. Only you know which status you expect. `response.Status` is the whole status
   line, such as `404 Not Found`, and `response.StatusCode` is the number.
5. **Decode.** `json.NewDecoder(response.Body).Decode(&items)` reads the JSON straight from
   the body.

The `item` here has no `ID` field, and the server sends `"id"` anyway. The decoder skips
fields it has no place for, which is what a client should do: the server may add fields
later, and an old client should keep working. The server in Chapter 45a was strict with
`DisallowUnknownFields`, because a stranger's mistake there would end up in its data. Be
strict in what you accept as a server, and relaxed in what you read as a client.

Stop the server with Ctrl+C, and run the program again:

```bash
go run exercises/46/01-list-items.go
```

On Windows you get something like this.

Output:

    Error: list items: Get "http://localhost:8080/api/items": dial tcp [::1]:8080: connectex: No connection could be made because the target machine actively refused it.
    exit status 1

On Ubuntu, the end of the first line is different.

Output:

    Error: list items: Get "http://localhost:8080/api/items": dial tcp 127.0.0.1:8080: connect: connection refused
    exit status 1

The error names the step (`list items`), the method and URL, and what went wrong: nothing
was listening on that port. The exact address in the middle can differ. Start the server
again before you go on.

::: warn
Leaving out `defer response.Body.Close()` gives no error, and a short program like this
one still works. A program that makes many requests slowly runs out of connections and
memory, and then fails in strange ways. Close every body, even when you do not read it.
:::

## Building a URL safely

The server can search: `/api/items?q=tea`. Gluing the search onto the URL with `+` breaks
as soon as the words contain a space, a `&` or a `#`, since those mean something in a URL.
The package **`net/url`** builds the URL properly. This is
`exercises/46/02-search.go`:

```go
// searchURL returns server + /api/items?q=search, with the search encoded.
func searchURL(server string, search string) (string, error) {
	u, err := url.Parse(server)
	if err != nil {
		return "", fmt.Errorf("the server address %q is not valid: %w", server, err)
	}
	u = u.JoinPath("api", "items")

	query := url.Values{}
	query.Set("q", search)
	u.RawQuery = query.Encode()

	return u.String(), nil
}
```

- **`url.Parse`** splits an address into its parts, such as the host, the path and the
  query, and gives a `*url.URL`.
- **`u.JoinPath("api", "items")`** adds parts to the path, with exactly one `/` between
  them, whether or not the server address ends in `/`.
- **`url.Values`** is a map from names to values, the same type as `r.URL.Query()` on the
  server in Chapter 42. `Set` puts in one value.
- **`query.Encode()`** turns it into query text, and escapes anything that needs it.
- **`u.String()`** puts the parts back together into one address.

`main` joins the words on the command line with spaces and searches for them:

```bash
go run exercises/46/02-search.go green tea
```

Output:

    Asking for http://localhost:8080/api/items?q=green+tea
    2: Green tea

In a query, a space is written as `+`. The server turns it back into a space, finds the
item, and the program prints its ID and name. A search with no match prints
`Nothing found.`, because the server sent `[]`.

::: try-this
Run `exercises/46/02-search.go` with the words `salt & pepper`, in double quotes so that
the terminal passes them as they are: in PowerShell and in bash, `&` means something of
its own. Look at the address it prints: what did `&` become?
Then change `searchURL` to build the address with `+` only, and run it again.
:::

## Sending JSON

Creating an item takes a `POST` with a JSON body. This is the function that does the work in
`exercises/46/03-add-item.go`:

```go
func addItem(ctx context.Context, client *http.Client, server string, input itemInput) (item, error) {
	body, err := json.Marshal(input)
	if err != nil {
		return item{}, fmt.Errorf("add item: %w", err)
	}

	request, err := http.NewRequestWithContext(ctx, "POST", server+"/api/items", bytes.NewReader(body))
	if err != nil {
		return item{}, fmt.Errorf("add item: %w", err)
	}
	request.Header.Set("Content-Type", "application/json")

	response, err := client.Do(request)
	if err != nil {
		return item{}, fmt.Errorf("add item: %w", err)
	}
	defer response.Body.Close()

	if response.StatusCode != http.StatusCreated {
		return item{}, fmt.Errorf("add item: %w", readAPIError(response))
	}

	var created item
	err = json.NewDecoder(response.Body).Decode(&created)
	if err != nil {
		return item{}, fmt.Errorf("add item: %w", err)
	}
	return created, nil
}
```

The five steps are the same, with three changes:

- **The body.** `json.Marshal` turns the input into bytes. A request body must be a
  reader, and **`bytes.NewReader`** makes one from a `[]byte`, as `strings.NewReader` does
  from a string.
- **The header.** `request.Header.Set` says that the body is JSON. It is the same
  `Content-Type` that `curl -H` sent in Chapter 45a.
- **The status.** Success is 201 Created, not 200.

When the server says no, it sends `{"error": "..."}`. That message is far more useful than
`400 Bad Request` alone, so the program reads it into an error of its own type:

```go
// apiError is a reply from the server that was not a success.
type apiError struct {
	Status  int
	Message string
}

func (e *apiError) Error() string {
	return fmt.Sprintf("the server replied %d: %s", e.Status, e.Message)
}

// readAPIError turns an error response into an *apiError. If the body is not
// the JSON the server usually sends, the status text is used instead.
func readAPIError(response *http.Response) error {
	var reply errorReply
	err := json.NewDecoder(response.Body).Decode(&reply)
	if err != nil || reply.Error == "" {
		return &apiError{Status: response.StatusCode, Message: http.StatusText(response.StatusCode)}
	}
	return &apiError{Status: response.StatusCode, Message: reply.Error}
}
```

`error` is an interface with one method, `Error() string`. Like any interface from
Chapter 29a, it is satisfied by any type with that method, so `*apiError` is an error, and it carries the status as a
number. Not every error reply is JSON: the 405 from the router in Chapter 45a was plain
text. Then `Decode` fails, and `readAPIError` falls back on **`http.StatusText`**, which
gives the standard text for a status, such as `Method Not Allowed`.

`addItem` wraps the `*apiError` with `%w`, so `main` can find it again with `errors.As`,
from Chapter 33a, and treat a refusal differently from a network failure:

```go
created, err := addItem(context.Background(), client, *server, input)

var refused *apiError
if errors.As(err, &refused) && refused.Status == http.StatusBadRequest {
	fmt.Fprintln(os.Stderr, "The server did not accept the item:", refused.Message)
	os.Exit(1)
}
if err != nil {
	fmt.Fprintln(os.Stderr, "Error:", err)
	os.Exit(1)
}

fmt.Printf("Added %s (quantity %d) with id %d.\n", created.Name, created.Quantity, created.ID)
```

Three runs, the last two with bad input. With no `-name`, the name is empty:

```bash
go run exercises/46/03-add-item.go -name Soap -quantity 3
```

Output:

    Added Soap (quantity 3) with id 4.

```bash
go run exercises/46/03-add-item.go -quantity 3
```

Output:

    The server did not accept the item: the name is empty
    exit status 1

```bash
go run exercises/46/03-add-item.go -name Salt -quantity 5000
```

Output:

    The server did not accept the item: the quantity must be from 1 to 1000
    exit status 1

Soap gets the ID 4, because 3 was used in Chapter 45a and is never given out again. The
client does not check the name or the quantity itself. The server checks them anyway, and
the client passes the message on. Checking in both places would mean keeping two copies of
the rules in step.

## Homework

Homework starters are in `exercises/46/homework/`. Each one runs as it is, with a
placeholder. Both problems talk to your homework servers from Chapter 45a: start the
solution in `exercises/45/homework/solutions/` in another terminal first. Those servers use
port 8080 too, so stop the items server with Ctrl+C before you start one.

::: homework
### Problem 1 — A quote client

Open `exercises/46/homework/01-quote-client.go`. Write `getQuote`, which asks the quotes
server for `GET /api/quotes/{id}` and decodes the quote. Any status other than 200 is an
error that names the status. `main` is finished: it reads `-id` and prints the quote.

### Problem 2 — A temperature client

Open `exercises/46/homework/02-convert-client.go`. Write `toFahrenheit`, which sends
`{"celsius": C}` to `POST /api/convert` and returns the Fahrenheit value. When the status
is not 200, return an error with the status and the server's message. `main` is finished:
it converts five temperatures, and the last one is refused.
:::

Stuck or done? Open the [homework solutions page](46-calling-an-api-solutions.html).

The chapter continues in [46a. Many requests and a tested client](46a-tested-client.html).
