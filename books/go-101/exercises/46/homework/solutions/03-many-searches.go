// Homework 46a, problem 1: Many searches at once. Solution.
//
// Start the Chapter 45a items server first, in another terminal:
//   cd exercises/45/03-items-api
//   go run .
//
// Run with: go run exercises/46/homework/solutions/03-many-searches.go

package main

import (
	"context"
	"encoding/json"
	"flag"
	"fmt"
	"net/http"
	"net/url"
	"sync"
	"time"
)

type item struct {
	ID   int    `json:"id"`
	Name string `json:"name"`
}

// searchURL returns server + /api/items?q=words, with words encoded.
func searchURL(server string, words string) (string, error) {
	u, err := url.Parse(server)
	if err != nil {
		return "", fmt.Errorf("the server address %q is not valid: %w", server, err)
	}
	u = u.JoinPath("api", "items")

	query := url.Values{}
	query.Set("q", words)
	u.RawQuery = query.Encode()

	return u.String(), nil
}

// countMatches asks for address, and returns the number of items in the reply.
func countMatches(ctx context.Context, client *http.Client, address string) (int, error) {
	request, err := http.NewRequestWithContext(ctx, "GET", address, nil)
	if err != nil {
		return 0, err
	}

	response, err := client.Do(request)
	if err != nil {
		return 0, err
	}
	defer response.Body.Close()

	if response.StatusCode != http.StatusOK {
		return 0, fmt.Errorf("the server replied %s", response.Status)
	}

	var items []item
	err = json.NewDecoder(response.Body).Decode(&items)
	if err != nil {
		return 0, err
	}
	return len(items), nil
}

// searchOne builds the address for words and counts the items that match.
func searchOne(ctx context.Context, client *http.Client, server string, words string) (int, error) {
	address, err := searchURL(server, words)
	if err != nil {
		return 0, err
	}
	return countMatches(ctx, client, address)
}

func main() {
	server := flag.String("server", "http://localhost:8080", "address of the items server")
	flag.Parse()

	words := []string{"rice", "tea", "green tea", "salt & pepper", "SOAP"}
	client := &http.Client{Timeout: 10 * time.Second}
	ctx := context.Background()

	counts := make([]int, len(words))
	errs := make([]error, len(words))

	var wg sync.WaitGroup
	for i, word := range words {
		wg.Go(func() {
			// Each goroutine writes only its own place in the slices.
			counts[i], errs[i] = searchOne(ctx, client, *server, word)
		})
	}
	wg.Wait()

	for i, word := range words {
		if errs[i] != nil {
			fmt.Printf("%-15q error: %v\n", word, errs[i])
			continue
		}
		fmt.Printf("%-15q %d found\n", word, counts[i])
	}
}
