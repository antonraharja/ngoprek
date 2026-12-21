// Homework 47b, problem 2: Ask go vet.
//
// This program compiles and runs, but three of its lines are wrong, and its
// output shows it. Do not look for them yourself: run go vet, read each
// message, and fix the line it names. Done means go vet prints nothing, and
// the program prints:
//   Order 17 for Keiko: 3 items
//   Total: 4500
//   time=... level=INFO msg="order saved" id=17 total=4500
//
// Run with: go run exercises/47/homework/07-vet-these.go
// Check with: go vet exercises/47/homework/07-vet-these.go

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

	fmt.Printf("Order %d for %d: %d items\n", id, customer, items)
	fmt.Println("Total: %d", total)
	logger.Info("order saved", "id", id, total)
}
