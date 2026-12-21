# 40. From Go to the web

So far every program you have written runs in the terminal, does its work, and
stops. A web server is different. It starts, waits, answers whoever asks, and
keeps waiting until you stop it. This part builds web servers with Go's standard
library, and Part 10 turns them into real apps. Nothing needs to be installed,
because everything is already part of Go.

The Go is what you already know. Only the job is new.

## A browser and a server

Two programs are involved when you open a web page:

- The **browser** (Edge, Chrome, Firefox) is the program in front of you. It asks
  for pages and shows them.
- The **server** is a program that waits for those questions and answers them.
  It may be on another continent, or it may be on your own computer.

The question is called a **request**, and the answer is called a **response**.
Each request gets one response, and then that exchange is over. The rules for how
they are written are called **HTTP**.

A request says, in effect:

    GET /about

**`GET`** is the **method**, the kind of request. `GET` means "give me this".
`/about` is the **path**, the thing being asked for. A response says how it went,
and then gives the content:

    200 OK

    This is the about page.

## URLs, localhost and ports

You type a **URL** in the browser's address bar. Here is one, in parts:

    http://localhost:8080/about

| Part | Meaning |
|------|---------|
| `http://` | Use the HTTP rules. |
| `localhost` | The computer to talk to. |
| `8080` | The port on that computer. |
| `/about` | The path to ask for. |

**`localhost`** is a special name that always means *this computer*. A request to
`localhost` never leaves your machine, which makes it a good place to learn.

A computer can run many servers at once, so each one listens on a numbered **port**. A
port is like a door number in a building: `localhost` is the building, and `8080` is the
door. Normal websites use port 80 for `http://` or 443 for `https://`, which is HTTP
with encryption, and browsers leave those out of the address. For practice, programmers
usually choose a number such as 8080.

## Status codes

The first line of every response has a **status code**, a number that says how the
request went. These are the ones this book uses:

| Code | Name | Meaning |
|------|------|---------|
| 200 | OK | It worked. Here is the content. |
| 303 | See Other | Go and ask for this other address. |
| 400 | Bad Request | The request has a mistake in it. |
| 404 | Not Found | There is nothing at this path. |
| 405 | Method Not Allowed | This path exists, but not for this method. |
| 500 | Internal Server Error | The server itself had a problem. |

Codes starting with 2 mean that all went well, 3 means "look elsewhere", 4 means
that the request was wrong, and 5 means that the server was wrong. Choosing the
right one is part of writing a server, because an error should say whose fault it
is.

## The smallest server

Here is `exercises/40/01-smallest-server.go`:

```go
// Chapter 40 example: the smallest web server.
// Run with: go run exercises/40/01-smallest-server.go
// Then open http://localhost:8080 in a browser. Press Ctrl+C to stop it.

package main

import (
	"fmt"
	"net/http"
)

func handleHome(w http.ResponseWriter, r *http.Request) {
	fmt.Fprintln(w, "Hello from Go!")
}

func main() {
	http.HandleFunc("/", handleHome)

	fmt.Println("Server running at http://localhost:8080")
	fmt.Println("Press Ctrl+C to stop it.")

	err := http.ListenAndServe("localhost:8080", nil)
	if err != nil {
		fmt.Println("Server stopped:", err)
	}
}
```

Run it from your `Go` folder, as usual:

```bash
go run exercises/40/01-smallest-server.go
```

It prints two lines.

Output:

    Server running at http://localhost:8080
    Press Ctrl+C to stop it.

Then nothing else happens, and you do not get your prompt back. **That is
correct.** The program has not frozen. It is waiting for requests, and it does not
finish on its own.

Now open a browser, and type this in the address bar:

    http://localhost:8080

The page says `Hello from Go!`.

::: note
The first time you run a server, Windows may show a firewall window asking whether to
allow it. This server listens only on `localhost`, so it does not need any access
through the firewall. You can choose not to allow it, and the page will still work in
your browser. Ubuntu has no firewall switched on by default, so it shows no such window.
:::

## Stopping it

Click in the terminal where the server is running, and press **Ctrl + C**. The prompt
comes back, and `go run` may print a short line about how the program ended. On Ubuntu,
it is `signal: interrupt`. That line is normal. Reload the page in the browser now, and
it says that it cannot connect, because nothing is answering any more.

Every time you change the code, stop the server and run it again. The running
program does not notice that the file has changed.

## What each part does

**`func handleHome(w http.ResponseWriter, r *http.Request)`** is a function like
any other, with two parameters. A function with exactly these parameters is called
a **handler**. You do not call it yourself. The server calls it once for each
request, and runs each request in its own goroutine, as in Chapter 36. Two
visitors can be served at the same time. Chapter 44 shows what that means for
data that handlers share.

- `r` is a pointer to a struct that describes the **r**equest: the method, the
  path and so on.
- `w` is where you **w**rite the response.

**`fmt.Fprintln(w, "Hello from Go!")`** is `fmt.Println` with one change. The extra
`F` means that it writes to the place you name first, here `w`, instead of to the
terminal. `w` is an interface value, as in Chapter 29, which is why `fmt` can write
to it without knowing anything about the web.

**`http.HandleFunc("/", handleHome)`** connects a path to a handler. You pass the
function's name with no `()`, as you did with `slices.SortFunc`, because the server
will call it later. The pattern `"/"` matches every path, so `/anything` gets the
same answer. Chapter 41 changes that.

**`http.ListenAndServe("localhost:8080", nil)`** starts the server. It holds on and
does not return while the server is running, and that is why the program does not
finish. It returns only when something goes wrong, so if the next line runs, there
is an error to report. `nil` says to use the routes that `http.HandleFunc` set up.

## Why `localhost:8080`

The address has two parts: which network to listen on, and the port.
`"localhost:8080"` means that only programs on your own computer can connect.
Nobody on your Wi-Fi or at school can reach it.

You will see examples elsewhere that write `":8080"`, with nothing in front of the
colon. That listens on every network the computer is connected to, so other
computers may be able to reach your program. While you are learning, your server
will have mistakes in it, as every first program does, so keep it where only you
can reach it. Every program in this book uses `localhost`.

## When the port is already in use

Only one program at a time can listen on a port. Start the server in a second
terminal while the first is still running, and it stops at once. You can open a
second terminal with the **+** button in VS Code's terminal panel.

Output:

    Server running at http://localhost:8080
    Press Ctrl+C to stop it.
    Server stopped: listen tcp 127.0.0.1:8080: bind: Only one usage of each socket address (protocol/network address/port) is normally permitted.

On Ubuntu, the end of the message after `bind:` is `address already in use`. It means the same thing.

The first two lines print before the server tries to start. The third is the error
from `ListenAndServe`, which is why that error is worth checking: without the check,
the program would end with no explanation. `127.0.0.1` is the number that `localhost`
stands for.

Here is what to do:

1. Look for another terminal that is still running a server, and press **Ctrl + C**
   there. This is nearly always the answer.
2. If you cannot find it, close VS Code completely and open it again, which ends
   the programs in its terminals.
3. If another program on your computer uses the port, change `8080` to `8081` in
   your code, in both places, and use that number in the browser.

## Seeing the requests

`exercises/40/02-see-the-request.go` has one handler, which reports each request in
two places:

```go
func handleAll(w http.ResponseWriter, r *http.Request) {
	fmt.Printf("Request: %s %q\n", r.Method, r.URL.Path)
	fmt.Fprintf(w, "You sent %s for the path %s\n", r.Method, r.URL.Path)
}
```

`fmt.Printf` goes to the terminal, for you. `fmt.Fprintf` goes to `w`, for the
visitor. `r.Method` and `r.URL.Path` are fields of the request. Open
`http://localhost:8080/some/page`, and the browser shows this line.

Output:

    You sent GET for the path /some/page

The terminal may show more than you expected.

Output:

    Request: GET "/some/page"
    Request: GET "/favicon.ico"

You asked for one page, and there are two requests. Browsers ask for
`/favicon.ico`, the small picture on the tab, by themselves. A server gets requests
that you did not plan for, and this is the first of them. Browsers remember the
answer for a while, so the second line may not appear on every reload.

::: try-this
With `02-see-the-request.go` running, open three different paths in the browser,
such as `/`, `/hello` and `/a/b/c`. Then stop the server, and reload the page to
see what the browser says.
:::

## Asking without a browser

A browser hides the status code and the **headers**, extra lines of facts about the
response that are explained below. A command called `curl` sends one request and prints
the whole response. Windows 11 includes it as `curl.exe`. On Ubuntu it is `curl`, and if
the terminal says the command is not found, install it with `sudo apt install curl`.
While the server runs, open a second terminal and type the line for your system.

Windows:

```bash
curl.exe -i http://localhost:8080/
```

Ubuntu:

```bash
curl -i http://localhost:8080/
```

The `-i` includes the status and the headers. With `01-smallest-server.go`, the
response looks like this.

Output:

    HTTP/1.1 200 OK
    Date: Wed, 04 Nov 2026 18:24:43 GMT
    Content-Length: 15
    Content-Type: text/plain; charset=utf-8

    Hello from Go!

The first line is the status. The next lines are **headers**, which are facts about
the response. A blank line follows, and then the **body**, the content itself. Your
date will differ. Go filled in the headers without being asked.

::: warn
In PowerShell, type `curl.exe` in full. The short name `curl` may run a different
command, with different options. On Ubuntu, `curl` is the real command, so type it
without `.exe`.
:::

## How what you know maps to a server

Nothing in the rest of this part replaces what you have learned. It all has a
place:

| You learned | On a server |
|-------------|-------------|
| Functions (Chapter 21) | Each path is answered by a handler function. |
| Errors (Chapter 21a) | An error decides which status the visitor gets. |
| `if` and `switch` (Chapter 16) | Check the request, and choose a response. |
| Atoi (Chapter 21a) | Everything in a request arrives as text. |
| Slices and maps (Chapters 22, 23) | The list of messages, or of players. |
| Structs (Chapter 26) | One message, one player, one page of data. |
| Pointers (Chapter 27) | `r` is a pointer, and it shares one request. |
| Interfaces (Chapter 29) | `w` is an interface, and many things can be written to. |
| Packages (Chapter 25) | `net/http`, and your own package for the rules. |
| A small type (Chapter 30) | A type that protects its data, and handlers that use it. |
| Files (Chapter 31) | Data that survives a restart. |
| Errors in depth (Chapter 33) | Wrapping an error, and choosing a status from it. |
| Goroutines (Chapter 36) | Each request runs in its own goroutine. |
| A mutex (Chapter 38) | Data that many requests share and change. |

## Homework

Homework starters are in `exercises/40/homework/`. Each one runs as it is. The
first three reply with a placeholder line, and the challenge starts as a working
server. Remember to stop each server with **Ctrl + C** before starting the next
one.

::: homework
### Problem 1 — Your own reply

Open `exercises/40/homework/01-your-own-reply.go`. Make the server reply with two
lines of text: your name on the first line, and your favourite food on the second.

### Problem 2 — Another port

Open `exercises/40/homework/02-another-port.go`. Make the server listen on port
`8081`, and change the printed address to match. Check that
`http://localhost:8081` works, and see what `http://localhost:8080` does now.

### Problem 3 — Echo the path

Open `exercises/40/homework/03-echo-the-path.go`. Reply with the method and the path
of the request, in a line like `GET /some/page`. Try three different paths in the
browser, and one with `curl.exe -i` (`curl -i` on Ubuntu).

### Challenge — A clear start error

Open `exercises/40/homework/04-clear-start-error.go`. Keep the address in one
constant, and use it in every place that needs it. When the server cannot start, it
should print these two lines and then the error itself:

    Could not start the server on localhost:8080.
    Is another copy still running?

Test it by running the program in two terminals at the same time.
:::

Stuck or finished? Open the [homework solutions
page](40-from-go-to-the-web-solutions.html).
