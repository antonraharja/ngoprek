// Chapter 39 example: a ticker sends the time on its channel at a steady beat.
// Run with: go run exercises/39/04-ticker.go

package main

import (
	"fmt"
	"time"
)

func main() {
	ticker := time.NewTicker(500 * time.Millisecond)
	defer ticker.Stop()

	stop := time.After(2200 * time.Millisecond)
	start := time.Now()

	for {
		select {
		case <-ticker.C:
			fmt.Println("tick at", time.Since(start).Round(100*time.Millisecond))
		case <-stop:
			fmt.Println("Done.")
			return
		}
	}
}
