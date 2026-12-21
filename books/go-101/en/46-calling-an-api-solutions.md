# 46. Calling an API — Homework solutions

The solutions are in `exercises/46/homework/solutions/`. Both are single files, run from your
`Go` folder, and each needs a server running in another terminal, as the problem says.

## Problem 1 — A quote client

**Problem.** Ask the quotes server for one quote, and decode it.

**How to think about it.** This is `listItems` from the chapter with a different path and
a different type: make the request, send it, close the body, check the status, decode. The
path holds the ID, so build it with `fmt.Sprintf`. An ID is a number, so it never needs
escaping. Every error is wrapped with `get quote N`, so the user knows which request
failed.

Stop the items server if it is running, since this server uses the same port, and start
this one in another terminal:

```bash
go run exercises/45/homework/solutions/01-quotes-api.go
```

**Worked solution.**

```go
func getQuote(ctx context.Context, client *http.Client, server string, id int) (quote, error) {
	address := fmt.Sprintf("%s/api/quotes/%d", server, id)
	request, err := http.NewRequestWithContext(ctx, "GET", address, nil)
	if err != nil {
		return quote{}, fmt.Errorf("get quote %d: %w", id, err)
	}

	response, err := client.Do(request)
	if err != nil {
		return quote{}, fmt.Errorf("get quote %d: %w", id, err)
	}
	defer response.Body.Close()

	if response.StatusCode != http.StatusOK {
		return quote{}, fmt.Errorf("get quote %d: the server replied %s", id, response.Status)
	}

	var q quote
	err = json.NewDecoder(response.Body).Decode(&q)
	if err != nil {
		return quote{}, fmt.Errorf("get quote %d: %w", id, err)
	}
	return q, nil
}
```

Two runs:

```bash
go run exercises/46/homework/solutions/01-quote-client.go -id 2
```

Output:

    "Errors are values."
      - Rob Pike

```bash
go run exercises/46/homework/solutions/01-quote-client.go -id 9
```

Output:

    Error: get quote 9: the server replied 404 Not Found
    exit status 1

**Common mistakes.**

- Leaving out the status check. For `-id 9`, the server sends `{"error": "..."}`, which
  decodes into a `quote` with no error, since a client ignores unknown fields. The program
  prints an empty quote, `""`, and claims success.
- Putting `defer response.Body.Close()` before the error check. When `client.Do` fails,
  `response` is `nil`, and the program crashes when the deferred call runs.
- Using `http.Get`, which has no timeout. It works here, but `main` made a client with a
  timeout for a reason.

## Problem 2 — A temperature client

**Problem.** Send a temperature as JSON with `POST`, and read either the answer or the
server's error message.

**How to think about it.** This is `addItem` from the chapter: marshal the request, wrap
the bytes in `bytes.NewReader`, set the `Content-Type`, send. The status to expect is 200,
since nothing is created. On any other status, decode `errorReply` from the body, and fall
back on the status line when the body is not the expected JSON, as `readAPIError` does.
The client's `convertRequest` has a plain `float64`. The pointer was the server's problem,
because the server must tell "missing" from `0`. The client always sends a value.

Stop the items server if it is running, since this server uses the same port, and start
this one in another terminal:

```bash
go run exercises/45/homework/solutions/02-convert-api.go
```

**Worked solution.**

```go
func toFahrenheit(ctx context.Context, client *http.Client, server string, celsius float64) (float64, error) {
	body, err := json.Marshal(convertRequest{Celsius: celsius})
	if err != nil {
		return 0, fmt.Errorf("convert: %w", err)
	}

	request, err := http.NewRequestWithContext(ctx, "POST", server+"/api/convert", bytes.NewReader(body))
	if err != nil {
		return 0, fmt.Errorf("convert: %w", err)
	}
	request.Header.Set("Content-Type", "application/json")

	response, err := client.Do(request)
	if err != nil {
		return 0, fmt.Errorf("convert: %w", err)
	}
	defer response.Body.Close()

	if response.StatusCode != http.StatusOK {
		var reply errorReply
		err := json.NewDecoder(response.Body).Decode(&reply)
		if err != nil || reply.Error == "" {
			return 0, fmt.Errorf("convert: the server replied %s", response.Status)
		}
		return 0, fmt.Errorf("convert: the server replied %d: %s", response.StatusCode, reply.Error)
	}

	var reply convertReply
	err = json.NewDecoder(response.Body).Decode(&reply)
	if err != nil {
		return 0, fmt.Errorf("convert: %w", err)
	}
	return reply.Fahrenheit, nil
}
```

Output:

     -40.0 C =  -40.0 F
       0.0 C =   32.0 F
      21.5 C =   70.7 F
     100.0 C =  212.0 F
    -300.0 C: convert: the server replied 400: celsius cannot be below -273.15

The rounding to one decimal place is done by the server. The client only prints.

**Common mistakes.**

- Passing `body` itself to `http.NewRequestWithContext`. A `[]byte` is not a reader, and
  Go stops with `cannot use body (variable of type []byte) as io.Reader value`.
- Forgetting the `Content-Type` header. This server does not check it, so the program
  still works, but other servers refuse a JSON body without it.
- Expecting 201, as in the chapter. Every conversion then looks like an error, with the
  message `the server replied 200 OK`.

## Done?

Your programs can now make a request with a timeout, build a URL safely, send and read
JSON, check the status and pass the server's message on. Chapter 46 continues in
[46a. Many requests and a tested client](46a-tested-client.html), which sends several requests
at once and tests a client without a real server.
