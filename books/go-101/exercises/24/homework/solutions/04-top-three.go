package main

import (
	"fmt"
	"slices"
	"strconv"
	"strings"
)

func main() {
	scores := []int{30, 12, 45, 7, 24, 50}
	slices.Sort(scores)
	slices.Reverse(scores)

	parts := []string{}
	for _, score := range scores[:3] {
		parts = append(parts, strconv.Itoa(score))
	}

	fmt.Println(strings.Join(parts, " "))
}
