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
