# 42. Requests and forms

So far, a request has only chosen a page. Now the visitor sends you data, in the
address or in a form. This chapter reads that data, checks it, and answers with the
right status. It also shows the one mistake that a web programmer must never make.

## All input is untrusted

Everything in a request comes from outside your program. A visitor can type anything
into a form, change the address by hand, or send a request with no browser at all,
as you have done with curl. A limit in your HTML, such as a drop-down list, does
not limit what can arrive.

So every handler follows the same steps:

1. Read the value. It is always a string.
2. Check it. If it is wrong, reply with an error status and `return`.
3. Do the work.

This is the validation from Chapter 20, with a status code in place of asking again.

## The query string

The part of a URL after `?` is the **query string**. It holds names and values:

    http://localhost:8080/add?a=2&b=3

`a` has the value `2`, and `b` has the value `3`, with `&` between them.
`r.URL.Query()` takes this apart, and `.Get` reads one value. Here is
`exercises/42/01-query-string.go`:

```go
// Chapter 42 example: reading values from the query string.
// Run with: go run exercises/42/01-query-string.go

package main

import (
	"fmt"
	"net/http"
	"strconv"
)

func handleHello(w http.ResponseWriter, r *http.Request) {
	name := r.URL.Query().Get("name")
	if name == "" {
		http.Error(w, "Please give a name, as in /hello?name=Keiko", http.StatusBadRequest)
		return
	}

	w.Header().Set("Content-Type", "text/plain; charset=utf-8")
	fmt.Fprintf(w, "Hello, %s!\n", name)
}

func handleAdd(w http.ResponseWriter, r *http.Request) {
	query := r.URL.Query()

	a, err := strconv.Atoi(query.Get("a"))
	if err != nil {
		http.Error(w, "a must be a whole number.", http.StatusBadRequest)
		return
	}

	b, err := strconv.Atoi(query.Get("b"))
	if err != nil {
		http.Error(w, "b must be a whole number.", http.StatusBadRequest)
		return
	}

	fmt.Fprintf(w, "%d + %d = %d\n", a, b, a+b)
}

func main() {
	http.HandleFunc("GET /hello", handleHello)
	http.HandleFunc("GET /add", handleAdd)

	fmt.Println("Server running at http://localhost:8080")
	fmt.Println("Press Ctrl+C to stop it.")

	err := http.ListenAndServe("localhost:8080", nil)
	if err != nil {
		fmt.Println("Server stopped:", err)
	}
}
```

`Get` returns an empty string for a name that is missing, the same as for an empty
value, so the check on `name` covers both. Numbers need `strconv.Atoi` and its error
check, as in Chapter 21a, and bad text becomes a status 400. The visitor made the
mistake, so it is a 4xx code. The results:

Windows:

```bash
curl.exe -i "http://localhost:8080/hello?name=Keiko"
```

Ubuntu:

```bash
curl -i "http://localhost:8080/hello?name=Keiko"
```

Output:

    HTTP/1.1 200 OK
    Hello, Keiko!

Windows:

```bash
curl.exe -i http://localhost:8080/hello
```

Ubuntu:

```bash
curl -i http://localhost:8080/hello
```

Output:

    HTTP/1.1 400 Bad Request
    Please give a name, as in /hello?name=Keiko

Windows:

```bash
curl.exe -i "http://localhost:8080/add?a=2&b=3"
```

Ubuntu:

```bash
curl -i "http://localhost:8080/add?a=2&b=3"
```

Output:

    HTTP/1.1 200 OK
    2 + 3 = 5

Windows:

```bash
curl.exe -i "http://localhost:8080/add?a=abc&b=3"
```

Ubuntu:

```bash
curl -i "http://localhost:8080/add?a=abc&b=3"
```

Output:

    HTTP/1.1 400 Bad Request
    a must be a whole number.

::: warn
Put double quotes around a URL that contains `&`. Without them, PowerShell stops with an
error about `&`, before `curl.exe` even runs. On Ubuntu, bash reads `&` as "run in the
background", and curl gets only part of the URL.
:::

A space cannot appear in a URL as it is, so it is written as `%20` or `+`:
`/hello?name=Keiko%20Ito` gives `Hello, Keiko Ito!`. `Get` decodes this for you. A
browser encodes a URL for you when you type one.

`handleHello` sets `Content-Type` to `text/plain` on purpose. The name came from the
visitor, and this says that the reply must not be read as HTML. The section on unsafe
output explains why.

::: try-this
Run `exercises/42/01-query-string.go`, and open
`http://localhost:8080/add?a=9223372036854775807&b=1`. The answer is negative. Atoi
accepted both numbers, and the sum did not fit in an int. How would you refuse
numbers that are too large?
:::

## Values in the path

A pattern can have a named **wildcard** in curly braces, which matches one part of the
path. `r.PathValue` reads it. This is `exercises/42/02-path-values.go`, inside and
below the handlers:

```go
func handlePlayer(w http.ResponseWriter, r *http.Request) {
	name := r.PathValue("name")

	w.Header().Set("Content-Type", "text/plain; charset=utf-8")
	fmt.Fprintf(w, "This is the page of %s.\n", name)
}

func handleSquare(w http.ResponseWriter, r *http.Request) {
	n, err := strconv.Atoi(r.PathValue("n"))
	if err != nil {
		http.Error(w, "The path must end in a whole number.", http.StatusBadRequest)
		return
	}
	if n < -1000 || n > 1000 {
		http.Error(w, "The number must be from -1000 to 1000.", http.StatusBadRequest)
		return
	}

	fmt.Fprintf(w, "%d squared is %d\n", n, n*n)
}

func main() {
	http.HandleFunc("GET /players/{name}", handlePlayer)
	http.HandleFunc("GET /square/{n}", handleSquare)
```

The results:

Windows:

```bash
curl.exe -i http://localhost:8080/players/Keiko
```

Ubuntu:

```bash
curl -i http://localhost:8080/players/Keiko
```

Output:

    HTTP/1.1 200 OK
    This is the page of Keiko.

Windows:

```bash
curl.exe -i http://localhost:8080/players/a/b
```

Ubuntu:

```bash
curl -i http://localhost:8080/players/a/b
```

Output:

    HTTP/1.1 404 Not Found
    404 page not found

Windows:

```bash
curl.exe -i http://localhost:8080/square/12
```

Ubuntu:

```bash
curl -i http://localhost:8080/square/12
```

Output:

    HTTP/1.1 200 OK
    12 squared is 144

Windows:

```bash
curl.exe -i http://localhost:8080/square/abc
```

Ubuntu:

```bash
curl -i http://localhost:8080/square/abc
```

Output:

    HTTP/1.1 400 Bad Request
    The path must end in a whole number.

Windows:

```bash
curl.exe -i http://localhost:8080/square/99999
```

Ubuntu:

```bash
curl -i http://localhost:8080/square/99999
```

Output:

    HTTP/1.1 400 Bad Request
    The number must be from -1000 to 1000.

The range check stops the overflow that you saw in the Try this box. `{name}` matches
one part only, so `/players/a/b` does not match, and `/players/` does not either.

Use the path for *which thing* you want, and the query string for *how* you want it.

## Forms

An HTML **form** lets a visitor type values, and turns them into a request:

```html
<form action="/message" method="post">
<p><label>Message: <input type="text" name="message"></label></p>
<p><button type="submit">Send</button></p>
</form>
```

- `action` is the path that the request goes to.
- `method` is `get` or `post`.
- `name` on each input is the name of the value. The visitor never sees it, and your
  handler asks for it by this name.

These are all the form elements that this part of the book uses:

| Element | What it does | Used in |
|---|---|---|
| `<form action="..." method="...">` | Holds the fields, and sends them to `action` with `method` when the visitor submits | This chapter onward |
| `<label>` | The text next to a field. Clicking it puts the cursor in the field | This chapter onward |
| `<input type="text" name="...">` | A one-line text box. `size="6"` makes it 6 characters wide | This chapter onward |
| `<input type="number" name="...">` | A text box that takes only a number in the browser. Your handler must still check the value, because a request does not have to come from the form | Not used; you may use it in your own forms |
| `<input type="hidden" name="..." value="...">` | A value the visitor does not see, sent with the others | The Web Scoreboard mini-project, to send the player's name with the points |
| `<button type="submit">` | The button that sends the form | This chapter onward |
| `<select name="...">` with `<option>` | A list to pick one item from. The `value` of the chosen `<option>` is sent | The Challenge at the end of this chapter |
| `<textarea name="...">` | A text box with several lines | The Guestbook mini-project |

## GET or POST

The method says what the request is for:

- **GET** asks for something, and changes nothing. A form with `method="get"` puts its
  values in the query string, where they can be seen, bookmarked and reloaded. A
  search box is a good example.
- **POST** sends something that changes things, such as adding a message. Its values go
  in the body of the request. A browser asks before sending one twice.

Browsers and other programs may repeat a GET whenever they like, and they may fetch
links before you click them. So anything that changes data must be a POST.

## Reading a form

`r.FormValue("message")` reads a value from a form. It looks in the body of a POST and
in the query string, so it works for both kinds. Like `Get`, it returns an empty string
for a missing value. Here is `exercises/42/03-form-post.go`:

```go
// Chapter 42 example: a form, POST, validation, and a redirect.
// Run with: go run exercises/42/03-form-post.go

package main

import (
	"fmt"
	"net/http"
	"strings"
	"unicode/utf8"
)

const maxMessageLength = 100

const formPage = `<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<title>Send a message</title>
</head>
<body>
<h1>Send a message</h1>
<form action="/message" method="post">
<p><label>Message: <input type="text" name="message"></label></p>
<p><button type="submit">Send</button></p>
</form>
</body>
</html>
`

const thanksPage = `<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<title>Thank you</title>
</head>
<body>
<h1>Thank you</h1>
<p>The message arrived. Look at the terminal.</p>
<p><a href="/">Send another</a></p>
</body>
</html>
`

func handleForm(w http.ResponseWriter, r *http.Request) {
	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	fmt.Fprint(w, formPage)
}

func handleMessage(w http.ResponseWriter, r *http.Request) {
	message := strings.TrimSpace(r.FormValue("message"))

	if message == "" {
		http.Error(w, "The message is empty.", http.StatusBadRequest)
		return
	}
	if utf8.RuneCountInString(message) > maxMessageLength {
		http.Error(w, "The message is too long.", http.StatusBadRequest)
		return
	}

	fmt.Printf("Received: %q\n", message)

	http.Redirect(w, r, "/thanks", http.StatusSeeOther)
}

func handleThanks(w http.ResponseWriter, r *http.Request) {
	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	fmt.Fprint(w, thanksPage)
}

func main() {
	http.HandleFunc("GET /{$}", handleForm)
	http.HandleFunc("POST /message", handleMessage)
	http.HandleFunc("GET /thanks", handleThanks)

	fmt.Println("Server running at http://localhost:8080")
	fmt.Println("Press Ctrl+C to stop it.")

	err := http.ListenAndServe("localhost:8080", nil)
	if err != nil {
		fmt.Println("Server stopped:", err)
	}
}
```

Run it, and open `http://localhost:8080`. Type a message and send it. The browser ends
up on the thanks page, and the terminal shows this line.

Output:

    Received: "Hello there"

The handler uses `%q` on purpose. The text came from a visitor and may contain line
endings, and `%q` keeps it on one line, in quotes.

`handleMessage` follows the three steps. `strings.TrimSpace` first, so that a message of
only spaces counts as empty. Then the two checks, each ending in `return`. To count
characters and not bytes, it uses `utf8.RuneCountInString` from Chapter 12. Only then
does it do the work, which here is one line of printing.

`curl.exe -d` (`curl -d` on Ubuntu) sends a POST with the values you give. Here are
the three paths through the handler:

Windows:

```bash
curl.exe -i -d "message=Hello there" http://localhost:8080/message
```

Ubuntu:

```bash
curl -i -d "message=Hello there" http://localhost:8080/message
```

Output:

    HTTP/1.1 303 See Other
    Location: /thanks

Windows:

```bash
curl.exe -i -d "message=" http://localhost:8080/message
```

Ubuntu:

```bash
curl -i -d "message=" http://localhost:8080/message
```

Output:

    HTTP/1.1 400 Bad Request
    The message is empty.

For a message that is too long, nobody wants to type 101 characters. Each shell can
repeat one for you. In PowerShell, `"x" * 101` is the text `x` 101 times. In the
Ubuntu terminal, `$(printf 'x%.0s' {1..101})` prints `x` once for each number from 1
to 101, and puts the result into the command:

Windows:

```bash
curl.exe -i -d ("message=" + "x" * 101) http://localhost:8080/message
```

Ubuntu:

```bash
curl -i -d "message=$(printf 'x%.0s' {1..101})" http://localhost:8080/message
```

Output:

    HTTP/1.1 400 Bad Request
    The message is too long.

And the wrong method:

Windows:

```bash
curl.exe -i http://localhost:8080/message
```

Ubuntu:

```bash
curl -i http://localhost:8080/message
```

Output:

    HTTP/1.1 405 Method Not Allowed
    Allow: POST

    Method Not Allowed

::: note
Go also limits how much it reads. `r.FormValue` reads at most 10 MB from the body of a
normal form. A larger body is refused: `r.FormValue` returns an empty string, so this
handler replies `The message is empty.` That is enough for these examples. The limit in
your own check is the one that the visitor sees.
:::

## Redirect after POST

A successful POST does not send a page. It sends a **redirect**, which tells the
browser to go somewhere else:

```go
http.Redirect(w, r, "/thanks", http.StatusSeeOther)
```

Status 303, `See Other`, and the header `Location: /thanks` make the browser send a new
`GET /thanks`. Why not reply with the thanks page directly? Because of the reload
button. Reloading repeats the last request. If the last request was the POST, a reload
sends the message again. After a redirect, the last request is the harmless GET, and
reloading only shows the thanks page again.

This pattern, POST and then redirect and then GET, is used on nearly every form on the
web. Use status 303, and `return` if any code follows the call.

::: try-this
In `exercises/42/03-form-post.go`, replace the `http.Redirect` line with
`fmt.Fprint(w, thanksPage)`. Restart, send a message, and reload the page. The browser
asks whether to send the form again. If you agree, the terminal shows the message a
second time. Put the redirect back afterwards.
:::

## Forgetting `return`

`http.Error` writes the response, but it does not end your function. Leave out the
`return` from `handleHello`, and the code carries on. A request with no name gets this body.

Output:

    Please give a name, as in /hello?name=Keiko
    Hello, !

The status is still 400, but the rest of the handler ran with bad data. In a handler
that saves things, it would save them. Every error check in a handler ends in `return`.

## Printing input into HTML is unsafe

Here is the mistake that this chapter promised. It looks harmless. This is
`exercises/42/04-unsafe-echo.go`, with its comment, and it is unsafe on purpose:

```go
func handleEcho(w http.ResponseWriter, r *http.Request) {
	text := r.URL.Query().Get("text")

	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	fmt.Fprintf(w, "<p>You said: %s</p>\n", text)
}
```

With `?text=hello`, the page says `You said: hello`. Now ask for this, with a piece of
HTML as the text. `-G` puts the value in the query string, and `--data-urlencode`
encodes it:

Windows:

```bash
curl.exe -i -G --data-urlencode "text=<script>alert('hello')</script>" http://localhost:8080/echo
```

Ubuntu:

```bash
curl -i -G --data-urlencode "text=<script>alert('hello')</script>" http://localhost:8080/echo
```

The response body is this line.

Output:

    <p>You said: <script>alert('hello')</script></p>

Your program has sent a `<script>` tag, and a browser runs what is inside it. You can
try this in your browser, by opening the address below. A small box should pop up.

    http://localhost:8080/echo?text=<script>alert('hello')</script>

In plain words: **the visitor has written part of your page.** A box is harmless, but
a script can do anything that the page can do. Worse, the text does not have to be
typed by the person who sees it. Someone can send a friend a link with a script in
it. Or, once a server saves messages, one visitor's message could run in the browser
of every later visitor.

This is known as **cross-site scripting**. The fix is to turn `<` into `&lt;` and the
other special characters into similar codes, so that the browser shows them as text.
Doing that by hand, in every handler, is easy to forget, so you will not do it by hand.
Chapter 43 uses a package that does it every time.

Until then, reply with `text/plain` when you print visitor input, as `handleHello`
does. A browser does not run anything in plain text.

::: warn
Never copy `handleEcho` into a real program. The same goes for building HTML with
`fmt.Fprintf` and any value from a request.
:::

## Homework

Homework starters are in `exercises/42/homework/`. Each one runs as it is and replies
with a placeholder line.

::: homework
### Problem 1 — Greet from the query string

Open `exercises/42/homework/01-greet.go`. `GET /greet?name=Keiko` replies with the plain
text `Good morning, Keiko.` A missing or empty name replies with status 400 and a short
message. Set the `Content-Type` to `text/plain`, because the name comes from the visitor.

### Problem 2 — Double from the path

Open `exercises/42/homework/02-double.go`. `GET /double/21` replies with
`21 doubled is 42`. Use `r.PathValue` and `strconv.Atoi`. A value that is not a whole
number, or that is not from `-1000000` to `1000000`, replies with status 400.

### Problem 3 — A rating form

Open `exercises/42/homework/03-rating-form.go`. The form is finished. Write
`handleRating`: read `rating` with `r.FormValue`, convert it with `strconv.Atoi`, and
reply with status 400 if it is not a whole number from 1 to 5. Otherwise print the
rating to the terminal, and redirect to `/thanks` with status 303.

### Challenge — A calculator

Open `exercises/42/homework/04-calculator.go`. Write a form with `method="get"` and
`action="/calc"`, with text inputs `a` and `b`, and a `<select>` named `op` with the
options `add`, `sub`, `mul` and `div`. Write `handleCalc`, which replies with text like
`6 div 3 = 2`.

These reply with status 400 and a useful message: `a` or `b` is not a whole number,
`a` or `b` is not from `-1000000` to `1000000`, `op` is not one of the four, and
division by 0. Think about why this form uses GET and not POST.
:::

Stuck or finished? Open the [homework solutions
page](42-requests-and-forms-solutions.html).
