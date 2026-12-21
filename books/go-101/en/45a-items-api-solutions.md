# 45a. The items API — Homework solutions

The solutions are in `exercises/45/homework/solutions/`. Both are single files, run from
your `Go` folder.

## Problem 1 — A quotes API

**Problem.** Serve a fixed list of quotes as JSON, all of them or one by ID.

**How to think about it.** The tags come first, since they decide what the client sees.
Then the two helpers, copied from the chapter, together with an `errorReply` struct for
`writeError`. The list handler is one line: the slice is already the reply. The single-quote
handler has the same three outcomes as `handleGetItem`: a bad ID, no such quote, or the
quote. With no store, finding the quote is the search loop from Chapter 20. The quotes
never change, so the handlers can read them with no mutex, as in Chapter 44.

**Worked solution.**

```go
type quote struct {
	ID     int    `json:"id"`
	Text   string `json:"text"`
	Author string `json:"author"`
}

type errorReply struct {
	Error string `json:"error"`
}

func handleListQuotes(w http.ResponseWriter, r *http.Request) {
	writeJSON(w, http.StatusOK, quotes)
}

func handleGetQuote(w http.ResponseWriter, r *http.Request) {
	id, err := strconv.Atoi(r.PathValue("id"))
	if err != nil {
		writeError(w, http.StatusBadRequest, "the id must be a whole number")
		return
	}

	for _, q := range quotes {
		if q.ID == id {
			writeJSON(w, http.StatusOK, q)
			return
		}
	}
	writeError(w, http.StatusNotFound, fmt.Sprintf("no quote has the id %d", id))
}
```

`writeJSON` and `writeError` are the ones from the chapter, unchanged. The results:

Windows:

```bash
curl.exe -i http://localhost:8080/api/quotes/2
```

Ubuntu:

```bash
curl -i http://localhost:8080/api/quotes/2
```

Output:

    HTTP/1.1 200 OK
    Content-Type: application/json

    {
      "id": 2,
      "text": "Errors are values.",
      "author": "Rob Pike"
    }

Windows:

```bash
curl.exe -i http://localhost:8080/api/quotes/9
```

Ubuntu:

```bash
curl -i http://localhost:8080/api/quotes/9
```

Output:

    HTTP/1.1 404 Not Found
    Content-Type: application/json

    {
      "error": "no quote has the id 9"
    }

Windows:

```bash
curl.exe -i http://localhost:8080/api/quotes/abc
```

Ubuntu:

```bash
curl -i http://localhost:8080/api/quotes/abc
```

Output:

    HTTP/1.1 400 Bad Request
    Content-Type: application/json

    {
      "error": "the id must be a whole number"
    }

The `return` inside the loop matters. Without it, the handler goes on after the loop and
writes a 404 after the quote. Go then prints `superfluous response.WriteHeader call` in
the terminal, as in Chapter 41.

**Common mistakes.**

- A tag with a space, such as `json: "text"`. Go does not complain, the tag is ignored,
  and the JSON says `"Text"`.
- Writing the not-found reply inside the loop, in an `else`. Then the first quote that
  does not match sends a 404, and the loop never reaches the right one.
- Sending errors with `http.Error`. It works, but the body is plain text, and a client
  that expects JSON cannot read it. In an API, every reply should be JSON.

## Problem 2 — A temperature API

**Problem.** Convert a temperature sent as JSON, and refuse bad input with a clear message.

**How to think about it.** Two structs: one for the request and one for the reply. The
tricky part is a missing `celsius`. With a plain `float64` field, `{}` decodes to `0`, and
the server would happily answer 32 °F. A pointer field starts as `nil`, and the decoder
only fills it when the field is there. So `nil` means missing, and `0` means a real zero.
After that, the handler has the same steps as `handleCreateItem`: decode, check, reply.
Rounding to one decimal place is `math.Round(x*10) / 10` from Chapter 13.

**Worked solution.**

```go
const maxBodyBytes = 1024
const absoluteZero = -273.15

// convertRequest uses a pointer, so that a missing celsius is nil and not 0.
type convertRequest struct {
	Celsius *float64 `json:"celsius"`
}

type convertReply struct {
	Celsius    float64 `json:"celsius"`
	Fahrenheit float64 `json:"fahrenheit"`
}

func handleConvert(w http.ResponseWriter, r *http.Request) {
	var input convertRequest
	err := readJSON(w, r, &input)
	if err != nil {
		writeError(w, http.StatusBadRequest, "invalid JSON: "+err.Error())
		return
	}
	if input.Celsius == nil {
		writeError(w, http.StatusBadRequest, "celsius is missing")
		return
	}

	celsius := *input.Celsius
	if celsius < absoluteZero {
		writeError(w, http.StatusBadRequest, "celsius cannot be below -273.15")
		return
	}

	fahrenheit := celsius*9/5 + 32
	fahrenheit = math.Round(fahrenheit*10) / 10
	writeJSON(w, http.StatusOK, convertReply{Celsius: celsius, Fahrenheit: fahrenheit})
}
```

`readJSON`, `writeJSON` and `writeError` are the chapter's, with the smaller limit. To try
it with curl, put each body in a file, as the chapter did, and send it with
`-d "@file"`. The replies:

| Body | Status | Reply |
|------|--------|-------|
| `{"celsius": 21.5}` | 200 | `{"celsius": 21.5, "fahrenheit": 70.7}` |
| `{"celsius": 0}` | 200 | `{"celsius": 0, "fahrenheit": 32}` |
| `{"celsius": -40}` | 200 | `{"celsius": -40, "fahrenheit": -40}` |
| `{}` | 400 | `celsius is missing` |
| `{"celsius": -300}` | 400 | `celsius cannot be below -273.15` |
| `{"celsius": 20, "kelvin": 293}` | 400 | `invalid JSON: json: unknown field "kelvin"` |

The replies are indented in the real output. JSON writes `32.0` as `32`: in JSON, a number
is just a number. The next chapter's homework writes a Go client for this server.

**Common mistakes.**

- A plain `float64` field. `{}` gives 32 °F, with status 200, and the client never learns
  that it forgot the temperature.
- Reading `*input.Celsius` before checking for `nil`. A body of `{}` then crashes the
  handler with `invalid memory address or nil pointer dereference`. The `net/http`
  package catches the crash and closes the connection, so the client gets no reply at
  all.
- Rounding with `float64(int(x*10)) / 10`. That cuts off instead of rounding, and goes the
  wrong way for negative numbers.

## Done?

You can now serve JSON: routes by method and path, replies with the right status codes,
and bodies read strictly with a size limit. [Chapter 45b](45b-testing-handlers.html)
tests handlers like these without starting a server.
