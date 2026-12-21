// Homework 45, problem 2: A strict order reader. Solution.
//
// Run with: go run exercises/45/homework/solutions/06-strict-order.go

package main

import (
	"encoding/json"
	"errors"
	"fmt"
	"io"
	"strings"
)

type order struct {
	Product  string `json:"product"`
	Quantity int    `json:"quantity"`
}

// decodeOrder reads exactly one JSON object with only known fields.
func decodeOrder(body io.Reader) (order, error) {
	var o order

	decoder := json.NewDecoder(body)
	decoder.DisallowUnknownFields()

	err := decoder.Decode(&o)
	if err != nil {
		return order{}, err
	}

	// A second Decode must find nothing at all, or there was extra data.
	err = decoder.Decode(&struct{}{})
	if !errors.Is(err, io.EOF) {
		return order{}, errors.New("the body must hold one JSON object only")
	}
	return o, nil
}

// checkOrder checks the values that decoding cannot check.
func checkOrder(o order) error {
	if o.Product == "" {
		return errors.New("the product is empty")
	}
	if o.Quantity < 1 || o.Quantity > 10 {
		return errors.New("the quantity must be from 1 to 10")
	}
	return nil
}

func main() {
	bodies := []string{
		`{"product": "Tea", "quantity": 3}`,
		`{"product": "Tea", "quantity": 30}`,
		`{"product": "   ", "quantity": 1}`,
		`{"product": "Tea"}`,
		`{"product": "Tea", "amount": 3}`,
		`{"product": "Tea", "quantity": 3}]`,
	}

	for _, body := range bodies {
		o, err := decodeOrder(strings.NewReader(body))
		if err != nil {
			fmt.Println("Invalid JSON:", err)
			continue
		}

		o.Product = strings.TrimSpace(o.Product)
		err = checkOrder(o)
		if err != nil {
			fmt.Println("Refused:", err)
			continue
		}
		fmt.Printf("OK: %d x %s\n", o.Quantity, o.Product)
	}
}
