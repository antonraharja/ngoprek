package main

import (
	"fmt"
	"strings"
)

func main() {
	items := []string{"milk", "bread", "eggs", "apples"}
	fmt.Println(strings.Join(items, ", "))
}
