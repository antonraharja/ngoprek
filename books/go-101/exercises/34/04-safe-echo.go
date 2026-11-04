// Chapter 34 example: the echo from Chapter 33, made safe with html/template.
// Run with: go run exercises/34/04-safe-echo.go

package main

import (
	"bytes"
	"fmt"
	"html/template"
	"net/http"
)

type echoPage struct {
	Text string
}

const echoText = `<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<title>Echo</title>
</head>
<body>
<p>You said: {{.Text}}</p>
<form action="/echo" method="get">
<p><input type="text" name="text" value="{{.Text}}"></p>
<p><button type="submit">Say it again</button></p>
</form>
</body>
</html>
`

var echoTemplate = template.Must(template.New("echo").Parse(echoText))

func handleEcho(w http.ResponseWriter, r *http.Request) {
	data := echoPage{Text: r.URL.Query().Get("text")}

	var page bytes.Buffer
	err := echoTemplate.Execute(&page, data)
	if err != nil {
		fmt.Println("Template error:", err)
		http.Error(w, "The page could not be built.", http.StatusInternalServerError)
		return
	}

	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	page.WriteTo(w)
}

func main() {
	http.HandleFunc("GET /echo", handleEcho)

	fmt.Println("Server running at http://localhost:8080")
	fmt.Println("Press Ctrl+C to stop it.")

	err := http.ListenAndServe("localhost:8080", nil)
	if err != nil {
		fmt.Println("Server stopped:", err)
	}
}
