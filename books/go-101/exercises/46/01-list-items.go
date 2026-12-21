// Chapter 46 example: asking the Chapter 45a server for its items.
// Start the server first, in another terminal:
//   cd exercises/45/03-items-api
//   go run .
// Run with: go run exercises/46/01-list-items.go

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

// item has only the fields this program uses. The server also sends "id",
// and the decoder skips it.
type item struct {
	Name     string `json:"name"`
	Quantity int    `json:"quantity"`
}

func listItems(ctx context.Context, client *http.Client, server string) ([]item, error) {
	request, err := http.NewRequestWithContext(ctx, "GET", server+"/api/items", nil)
	if err != nil {
		return nil, fmt.Errorf("list items: %w", err)
	}

	response, err := client.Do(request)
	if err != nil {
		return nil, fmt.Errorf("list items: %w", err)
	}
	defer response.Body.Close()

	if response.StatusCode != http.StatusOK {
		return nil, fmt.Errorf("list items: the server replied %s", response.Status)
	}

	var items []item
	err = json.NewDecoder(response.Body).Decode(&items)
	if err != nil {
		return nil, fmt.Errorf("list items: %w", err)
	}
	return items, nil
}

func main() {
	server := flag.String("server", "http://localhost:8080", "address of the items server")
	flag.Parse()

	client := &http.Client{Timeout: 10 * time.Second}

	items, err := listItems(context.Background(), client, *server)
	if err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		os.Exit(1)
	}

	fmt.Println("Items:", len(items))
	for _, it := range items {
		fmt.Printf("  %-12s %3d\n", it.Name, it.Quantity)
	}
}
