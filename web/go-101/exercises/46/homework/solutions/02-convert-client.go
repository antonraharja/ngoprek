// Homework 46, problem 2: A temperature client. Solution.
//
// Start the temperature server from homework 45a first, in another terminal:
//   go run exercises/45/homework/solutions/02-convert-api.go
//
// Run with: go run exercises/46/homework/solutions/02-convert-client.go

package main

import (
	"bytes"
	"context"
	"encoding/json"
	"flag"
	"fmt"
	"net/http"
	"time"
)

type convertRequest struct {
	Celsius float64 `json:"celsius"`
}

type convertReply struct {
	Celsius    float64 `json:"celsius"`
	Fahrenheit float64 `json:"fahrenheit"`
}

type errorReply struct {
	Error string `json:"error"`
}

func toFahrenheit(ctx context.Context, client *http.Client, server string, celsius float64) (float64, error) {
	body, err := json.Marshal(convertRequest{Celsius: celsius})
	if err != nil {
		return 0, fmt.Errorf("convert: %w", err)
	}

	request, err := http.NewRequestWithContext(ctx, "POST", server+"/api/convert", bytes.NewReader(body))
	if err != nil {
		return 0, fmt.Errorf("convert: %w", err)
	}
	request.Header.Set("Content-Type", "application/json")

	response, err := client.Do(request)
	if err != nil {
		return 0, fmt.Errorf("convert: %w", err)
	}
	defer response.Body.Close()

	if response.StatusCode != http.StatusOK {
		var reply errorReply
		err := json.NewDecoder(response.Body).Decode(&reply)
		if err != nil || reply.Error == "" {
			return 0, fmt.Errorf("convert: the server replied %s", response.Status)
		}
		return 0, fmt.Errorf("convert: the server replied %d: %s", response.StatusCode, reply.Error)
	}

	var reply convertReply
	err = json.NewDecoder(response.Body).Decode(&reply)
	if err != nil {
		return 0, fmt.Errorf("convert: %w", err)
	}
	return reply.Fahrenheit, nil
}

func main() {
	server := flag.String("server", "http://localhost:8080", "address of the temperature server")
	flag.Parse()

	client := &http.Client{Timeout: 10 * time.Second}
	temperatures := []float64{-40, 0, 21.5, 100, -300}

	for _, celsius := range temperatures {
		fahrenheit, err := toFahrenheit(context.Background(), client, *server, celsius)
		if err != nil {
			fmt.Printf("%6.1f C: %v\n", celsius, err)
			continue
		}
		fmt.Printf("%6.1f C = %6.1f F\n", celsius, fahrenheit)
	}
}
