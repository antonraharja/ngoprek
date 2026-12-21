# 41. Your first web server

The server in Chapter 40 gave the same answer to every path. A real one has a
different answer for each path, and refuses what it cannot do. This chapter adds
routes, HTML pages, headers and status codes.

## Routes

A **route** connects a pattern to a handler. Here is
`exercises/41/01-routes.go`:

```go
// Chapter 41 example: several routes with Go 1.22 patterns.
// Run with: go run exercises/41/01-routes.go

package main

import (
	"fmt"
	"net/http"
)

func handleHome(w http.ResponseWriter, r *http.Request) {
	fmt.Fprintln(w, "This is the home page.")
}

func handleAbout(w http.ResponseWriter, r *http.Request) {
	fmt.Fprintln(w, "This server was written in Go.")
}

func main() {
	http.HandleFunc("GET /{$}", handleHome)
	http.HandleFunc("GET /about", handleAbout)

	fmt.Println("Server running at http://localhost:8080")
	fmt.Println("Press Ctrl+C to stop it.")

	err := http.ListenAndServe("localhost:8080", nil)
	if err != nil {
		fmt.Println("Server stopped:", err)
	}
}
```

Run it from your `Go` folder. With `curl.exe -i` on Windows or `curl -i` on Ubuntu, you
can check each route. This book shows only the first line and the body from here on, and
leaves out headers that do not matter to the example.

Windows:

```bash
curl.exe -i http://localhost:8080/
```

Ubuntu:

```bash
curl -i http://localhost:8080/
```

Output:

    HTTP/1.1 200 OK
    This is the home page.

Windows:

```bash
curl.exe -i http://localhost:8080/about
```

Ubuntu:

```bash
curl -i http://localhost:8080/about
```

Output:

    HTTP/1.1 200 OK
    This server was written in Go.

Windows:

```bash
curl.exe -i http://localhost:8080/nothing
```

Ubuntu:

```bash
curl -i http://localhost:8080/nothing
```

Output:

    HTTP/1.1 404 Not Found
    404 page not found

You wrote no code for that 404. The router sends it when no pattern matches.

## Reading a pattern

Go 1.22 added methods and wildcards to patterns. `"GET /about"` has two parts, with
one space between them:

- `GET` says that the route answers only this method. It answers `HEAD` too, a kind
  of `GET` that asks for the headers only.
- `/about` is the path.

Send another method to that path, and Go gives the status 405 by itself. `-X POST`
asks curl to use `POST`:

Windows:

```bash
curl.exe -i -X POST http://localhost:8080/about
```

Ubuntu:

```bash
curl -i -X POST http://localhost:8080/about
```

Output:

    HTTP/1.1 405 Method Not Allowed
    Allow: GET, HEAD

    Method Not Allowed

`Allow` is a header that lists what would have worked.

`"GET /{$}"` looks strange, and it is there for a reason. **A pattern that ends in
`/` matches everything below it.** So `"GET /"` alone would catch `/nothing` too, and
reply with the home page and status 200. The `{$}` means "and stop here", so the
pattern matches `/` exactly.

When more than one pattern matches, the most specific one wins, so the order of the
`http.HandleFunc` lines does not matter.

These two mistakes do not stop the program, so they are hard to spot:

| You wrote | What happens |
|-----------|--------------|
| `"GET/about"` | With no space, Go reads `GET` as a computer name. `/about` gives 404. |
| `"get /about"` | Methods are case sensitive. A browser sends `GET`, and gets 405. |

Registering the same pattern twice crashes the program as soon as it starts. On Ubuntu,
the paths start with `/home/` and your user name, in place of `C:/`.

Output:

    panic: pattern "GET /about" (registered at C:/Workspace/Go/exercises/41/01-routes.go:22) conflicts with pattern "GET /about" (registered at C:/Workspace/Go/exercises/41/01-routes.go:21):
    GET /about matches the same requests as GET /about

::: try-this
Open `exercises/41/01-routes.go`. Add a route `GET /hours` that replies with your
opening hours. Then try `/hours/`, with a slash at the end, and see the status.
:::

## The two parameters

A handler always has the same two parameters.

**`r *http.Request`** is what the visitor sent. So far you have used `r.Method` and
`r.URL.Path`. Chapter 42 reads the rest.

**`w http.ResponseWriter`** is your side of the conversation. It is an interface
with three methods:

- `w.Write`, which sends part of the body. `fmt.Fprintf` calls it for you.
- `w.Header()`, which gives you the headers, so that you can set them.
- `w.WriteHeader(code)`, which sets the status. If you do not call it, the status is
  200.

The order matters, because a response goes out from the top down: status, headers, then
body. So **first set the headers, then the status, then write the body.** Once the body
has started, it is too late. Calling `WriteHeader` after writing does not change the
status, and Go complains in the terminal. If you swap the two lines in `handleCreated`
below, so that it writes the body first, the terminal shows this.

Output:

    2026/11/05 01:33:24 http: superfluous response.WriteHeader call from main.handleCreated (03-status-codes.go:29)

Setting a header after writing is simply ignored, with no message at all.

## A short look at HTML

A browser shows plain text as it is. To get a heading, a list or a link, the server
sends **HTML**: text with **tags** that tell the browser what each part is. This
section shows the little HTML that this book uses.

A tag is a name between angle brackets, such as `<p>`. Most tags come in pairs. The
**opening tag** `<p>` starts a paragraph, the **closing tag** `</p>`, with a slash,
ends it, and the text between them is the paragraph. A few tags stand alone and have
no closing tag, such as `<meta>` below.

An opening tag can carry **attributes**: extra facts written as `name="value"`. In
`<a href="/about">About</a>`, the tag is `a`, a link. Its attribute `href` says where
the link goes, and `About` is the text that the visitor clicks.

Every page in this book has the same frame. Here it is, with a note on each line. The
notes are HTML comments, between `<!--` and `-->`, which the browser does not show:

```html
<!DOCTYPE html>                <!-- this is an HTML page -->
<html>                         <!-- the whole page starts -->
<head>                         <!-- facts about the page, not shown in it -->
<meta charset="utf-8">         <!-- how the characters are stored -->
<title>Home</title>            <!-- the text on the browser tab -->
</head>
<body>                         <!-- what the visitor sees -->
<h1>Welcome</h1>               <!-- a big heading -->
<p>A paragraph of text.</p>    <!-- a paragraph -->
<p><a href="/about">About this server</a></p>   <!-- a link inside a paragraph -->
<ul>                           <!-- a list with bullets -->
<li>First item</li>            <!-- one item of the list -->
<li>Second item</li>
</ul>
</body>
</html>                        <!-- the whole page ends -->
```

Tags sit inside each other like boxes: the `<li>` items are inside the `<ul>`, and
everything the visitor sees is inside `<body>`. Close them in the opposite order to
the one you opened them in. `<h2>` is a smaller heading than `<h1>`, for a part of the
page.

The Web Scoreboard mini-project at the end of this part shows its players in a **table**. `<table>`
holds the table, `<tr>` is one row, `<th>` is a heading cell and `<td>` is an ordinary
cell:

```html
<table>
<tr><th>Name</th><th>Score</th></tr>
<tr><td>Ada</td><td>90</td></tr>
<tr><td>Keiko</td><td>40</td></tr>
</table>
```

Two more things appear in the pages of this book. An attribute `class="error"` gives a
tag a name for its look, such as red text. A `<style>` block inside `<head>` sets that
look, in a language called CSS. This book does not teach CSS. The few lines of it in
the projects are already written for you.

## Sending HTML

The browser has to be told that it is getting HTML. That is what the `Content-Type`
header does. Here is the important part of `exercises/41/02-html-page.go`:

```go
const homePage = `<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<title>Home</title>
</head>
<body>
<h1>Welcome</h1>
<p>This page came from a Go string.</p>
<p><a href="/about">About this server</a></p>
</body>
</html>
`

func handleHome(w http.ResponseWriter, r *http.Request) {
	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	fmt.Fprint(w, homePage)
}
```

The page is a raw string in backticks, from Chapter 12, so that it can span lines and
contain `"`. `fmt.Fprint` writes it with no format and no extra line ending.

`charset=utf-8` says how the characters are stored, so that text such as `é` shows
correctly. Always include it.

If you leave out the header, Go looks at the start of the body and guesses. Here it
would guess right. But a guess is not something to rely on, so set it yourself.

::: try-this
Open `exercises/41/02-html-page.go`. Run it, and click the link. Change
`text/html` to `text/plain` in one handler, and restart. What does the browser show
now? Change it back, then paste the table from the section above into `homePage`,
after the last paragraph, and restart to see it.
:::

## Status codes

`exercises/41/03-status-codes.go` has one handler for each way of setting a status:

```go
func handleOld(w http.ResponseWriter, r *http.Request) {
	http.NotFound(w, r)
}

func handlePrivate(w http.ResponseWriter, r *http.Request) {
	http.Error(w, "You may not see this page.", http.StatusForbidden)
}

func handleBroken(w http.ResponseWriter, r *http.Request) {
	http.Error(w, "Something went wrong on the server.", http.StatusInternalServerError)
}

func handleCreated(w http.ResponseWriter, r *http.Request) {
	w.WriteHeader(http.StatusCreated)
	fmt.Fprintln(w, "This reply has the status 201 Created.")
}
```

The results:

Windows:

```bash
curl.exe -i http://localhost:8080/old
```

Ubuntu:

```bash
curl -i http://localhost:8080/old
```

Output:

    HTTP/1.1 404 Not Found
    404 page not found

Windows:

```bash
curl.exe -i http://localhost:8080/private
```

Ubuntu:

```bash
curl -i http://localhost:8080/private
```

Output:

    HTTP/1.1 403 Forbidden
    You may not see this page.

Windows:

```bash
curl.exe -i http://localhost:8080/broken
```

Ubuntu:

```bash
curl -i http://localhost:8080/broken
```

Output:

    HTTP/1.1 500 Internal Server Error
    Something went wrong on the server.

Windows:

```bash
curl.exe -i http://localhost:8080/created
```

Ubuntu:

```bash
curl -i http://localhost:8080/created
```

Output:

    HTTP/1.1 201 Created
    This reply has the status 201 Created.

- **`http.NotFound(w, r)`** sends the same 404 as the router.
- **`http.Error(w, text, code)`** sends the status and the text as plain text. Use it
  for most errors.
- **`http.StatusForbidden`** and its relatives are constants for the numbers. They
  say what they mean, so use them in place of `403`.

Neither function ends your handler. They write a response, and then your code carries
on. So **write `return` after them**, when anything follows. The next chapter shows
what happens if you forget.

## Serving files from a folder

Sometimes a page needs a file exactly as it is, such as a stylesheet. Go can serve a
whole folder with two lines. This example needs its folder, so it is a module of its
own, in `exercises/41/04-static-files/`:

    04-static-files/
        go.mod
        main.go
        static/
            notes.txt
            style.css

The two lines, inside `main`:

```go
files := http.FileServer(http.Dir("static"))
http.Handle("GET /static/", http.StripPrefix("/static/", files))
```

`http.FileServer` is a ready-made handler that answers with files from a folder.
`http.StripPrefix` takes `/static/` off the path first, so `/static/notes.txt` looks
for `notes.txt` inside the folder. Because this handler is a value with a method and
not a function of yours, it goes in with `http.Handle` and not `http.HandleFunc`.

The folder name is relative to where the program runs, so run it from its own
folder:

```bash
cd exercises/41/04-static-files
go run .
```

To go back up to your `Go` folder afterwards:

```bash
cd ../../..
```

Open `http://localhost:8080`, and the heading is blue because of the file. The page
links to its stylesheet by a local path. Everything the page needs comes from your
own server. Requests for files outside the folder do not work:

Windows:

```bash
curl.exe -i http://localhost:8080/static/notes.txt
```

Ubuntu:

```bash
curl -i http://localhost:8080/static/notes.txt
```

Output:

    HTTP/1.1 200 OK
    These notes are a file in the static folder.

Windows:

```bash
curl.exe -i http://localhost:8080/main.go
```

Ubuntu:

```bash
curl -i http://localhost:8080/main.go
```

Output:

    HTTP/1.1 404 Not Found
    404 page not found

::: warn
A file server serves everything in its folder, and a request for `/static/` lists
the file names. Put only public files in it. The rest of this part does not need a
file server.
:::

## Homework

Homework starters are in `exercises/41/homework/`. Each one runs as it is and replies
with a placeholder line.

::: homework
### Problem 1 — Three pages

Open `exercises/41/homework/01-three-pages.go`. Make three routes that answer only
`GET`: the home page at `/`, a page at `/about`, and a page at `/contact`. Each one
replies with one line of plain text. Any other path must give 404, including
`/contact/extra`.

### Problem 2 — An HTML page

Open `exercises/41/homework/02-html-page.go`. Reply at `/` with an HTML page that has
a heading, a paragraph, and a list of three things you like. Keep the HTML in a
constant, and set the `Content-Type` header.

### Problem 3 — Status codes

Open `exercises/41/homework/03-status-codes.go`. Add three routes:

- `GET /ok` replies with status 200 and `All good.`
- `GET /gone` replies with `http.NotFound`.
- `GET /locked` replies with `http.Error`, the text `Locked.` and status 403.

Check the status of each one with `curl.exe -i` (`curl -i` on Ubuntu).

### Challenge — A small site

Open `exercises/41/homework/04-small-site.go`. Write a helper function:

```go
func writePage(w http.ResponseWriter, status int, title string, body string)
```

It sets the `Content-Type`, sets the status, and writes a whole HTML page with that
title and body. Use it from three handlers: the home page, `/about`, and a page of
your own. Every page has links to the other two. Then make your own 404 page: the
pattern `"GET /"` catches any GET path that no other route matches, so a handler
there can call `writePage` with `http.StatusNotFound`.
:::

Stuck or finished? Open the [homework solutions
page](41-first-web-server-solutions.html).
