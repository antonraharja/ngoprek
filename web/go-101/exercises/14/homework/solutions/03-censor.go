package main

import (
	"fmt"
	"strings"
)

func main() {
	message := "meet me at noon"

	dashed := strings.ReplaceAll(message, " ", "-")
	fmt.Println(dashed)
}
