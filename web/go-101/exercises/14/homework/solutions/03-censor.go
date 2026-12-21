package main

import (
	"fmt"
	"strings"
)

func main() {
	message := "this level is darn hard and darn long"
	banned := "darn"

	stars := strings.Repeat("*", len(banned))
	censored := strings.ReplaceAll(message, banned, stars)
	fmt.Println(censored)
}
