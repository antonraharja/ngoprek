// Homework 46a, problem 2: A quotes client type. Solution.
//
// Start the quotes server from homework 45a first, in another terminal:
//   go run exercises/45/homework/solutions/01-quotes-api.go
//
// Run with: go run exercises/46/homework/solutions/05-quote-client-type.go

package main

import (
	"context"
	"encoding/json"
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
	request, err := http.NewRequestWithContext(ctx, "GET", c.baseURL+path, nil)
	if err != nil {
		return err
	}

	response, err := c.httpClient.Do(request)
	if err != nil {
		return err
	}
	defer response.Body.Close()

	if response.StatusCode != http.StatusOK {
		return fmt.Errorf("the server replied %s", response.Status)
	}

	err = json.NewDecoder(response.Body).Decode(output)
	if err != nil {
		return fmt.Errorf("the reply is not valid JSON: %w", err)
	}
	return nil
}

// List returns every quote.
func (c *quoteClient) List(ctx context.Context) ([]quote, error) {
	var quotes []quote
	err := c.getJSON(ctx, "/api/quotes", &quotes)
	if err != nil {
		return nil, fmt.Errorf("list quotes: %w", err)
	}
	return quotes, nil
}

// Get returns the quote with this ID.
func (c *quoteClient) Get(ctx context.Context, id int) (quote, error) {
	var q quote
	err := c.getJSON(ctx, fmt.Sprintf("/api/quotes/%d", id), &q)
	if err != nil {
		return quote{}, fmt.Errorf("get quote %d: %w", id, err)
	}
	return q, nil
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
