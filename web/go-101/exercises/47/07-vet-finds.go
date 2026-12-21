// Chapter 47b example: this program compiles and runs, but it has two
// mistakes that go vet finds.
// Run with: go run exercises/47/07-vet-finds.go
// Check with: go vet exercises/47/07-vet-finds.go

package main

import (
	"fmt"
	"log/slog"
)

func main() {
	count := 3
	fmt.Printf("Saved %d notes to %s\n", count)
	slog.Info("saved", "count", count, "file")
}
