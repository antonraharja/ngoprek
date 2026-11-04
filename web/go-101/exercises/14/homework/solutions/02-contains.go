package main

import (
	"fmt"
	"strings"
)

func main() {
	sentence := "i am learning go this year"

	fmt.Println(strings.Contains(sentence, "go"))
	fmt.Println(strings.Contains(sentence, "cake"))
}
