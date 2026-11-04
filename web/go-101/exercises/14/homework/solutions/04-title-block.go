package main

import (
	"fmt"
	"strings"
)

func main() {
	title := "INVENTORY"

	border := strings.Repeat("-", len(title)+6)
	middle := fmt.Sprintf("-- %s --", title)

	fmt.Println(border)
	fmt.Println(middle)
	fmt.Println("Inside text goes here")
	fmt.Println(middle)
	fmt.Println(border)
}
