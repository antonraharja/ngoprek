// Homework 47b, problem 2: Ask go vet. (solution)
//
// Run with: go run exercises/47/homework/solutions/07-vet-these.go
// Check with: go vet exercises/47/homework/solutions/07-vet-these.go

package main

import (
	"fmt"
	"log/slog"
	"os"
)

func main() {
	logger := slog.New(slog.NewTextHandler(os.Stdout, nil))

	id := 17
	customer := "Keiko"
	items := 3
	total := 4500

	fmt.Printf("Order %d for %s: %d items\n", id, customer, items)
	fmt.Printf("Total: %d\n", total)
	logger.Info("order saved", "id", id, "total", total)
}
