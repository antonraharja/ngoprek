// Homework 46a, problem 2: A quotes client type.
//
// Start the quotes server from homework 45a first, in another terminal:
//   go run exercises/45/homework/solutions/01-quotes-api.go
// Write getJSON, which asks for c.baseURL + path, checks for status 200 and
// decodes the reply into output. Then write List and Get with it, in a few
// lines each. Any status other than 200 is an error that names the status,
// such as "get quote 9: the server replied 404 Not Found". main is finished.
//
// Run with: go run exercises/46/homework/05-quote-client-type.go

package main

import (
	"context"
	"errors"
	"fmt"
	"net/http"
	"os"
	"strings"
	"time"
)

type quote struct {
	ID     int    `json:"id"`
	Text   string `json:"text"`
	Author string `json:"author"`
}

// quoteClient talks to the quotes server at baseURL.
type quoteClient struct {
	baseURL    string
	httpClient *http.Client
}

func newQuoteClient(baseURL string) *quoteClient {
	return &quoteClient{
		baseURL:    strings.TrimSuffix(baseURL, "/"),
		httpClient: &http.Client{Timeout: 10 * time.Second},
	}
}

// getJSON sends a GET for path and decodes a 200 reply into output.
func (c *quoteClient) getJSON(ctx context.Context, path string, output any) error {
	// TODO: write your code here, in place of this placeholder line:
	return errors.New("TODO: getJSON is not written yet")
}

// List returns every quote.
func (c *quoteClient) List(ctx context.Context) ([]quote, error) {
	// TODO: call c.getJSON with "/api/quotes", in place of this placeholder line:
	return nil, errors.New("TODO: List is not written yet")
}

// Get returns the quote with this ID.
func (c *quoteClient) Get(ctx context.Context, id int) (quote, error) {
	// TODO: call c.getJSON with "/api/quotes/" and the id, in place of this placeholder line:
	return quote{}, errors.New("TODO: Get is not written yet")
}

func main() {
	client := newQuoteClient("http://localhost:8080")
	ctx := context.Background()

	quotes, err := client.List(ctx)
	if err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		os.Exit(1)
	}
	fmt.Println("Quotes:", len(quotes))

	for _, id := range []int{2, 9} {
		q, err := client.Get(ctx, id)
		if err != nil {
			fmt.Println("Error:", err)
			continue
		}
		fmt.Printf("%d: %q - %s\n", q.ID, q.Text, q.Author)
	}
}
