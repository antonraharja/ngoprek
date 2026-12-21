// Homework 46, problem 1: A quote client. Solution.
//
// Start the quotes server from homework 45a first, in another terminal:
//   go run exercises/45/homework/solutions/01-quotes-api.go
//
// Run with: go run exercises/46/homework/solutions/01-quote-client.go -id 2

package main

import (
	"context"
	"encoding/json"
	"flag"
	"fmt"
	"net/http"
	"os"
	"time"
)

type quote struct {
	ID     int    `json:"id"`
	Text   string `json:"text"`
	Author string `json:"author"`
}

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

func main() {
	server := flag.String("server", "http://localhost:8080", "address of the quotes server")
	id := flag.Int("id", 1, "which quote to get")
	flag.Parse()

	client := &http.Client{Timeout: 10 * time.Second}

	q, err := getQuote(context.Background(), client, *server, *id)
	if err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		os.Exit(1)
	}
	fmt.Printf("%q\n  - %s\n", q.Text, q.Author)
}
