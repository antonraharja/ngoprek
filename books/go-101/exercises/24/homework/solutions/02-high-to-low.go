package main

import (
	"fmt"
	"slices"
	"strconv"
	"strings"
)

func main() {
	nums := []int{30, 12, 7, 24}
	slices.Sort(nums)
	slices.Reverse(nums)

	parts := []string{}
	for _, n := range nums {
		parts = append(parts, strconv.Itoa(n))
	}

	fmt.Println(strings.Join(parts, " "))
}
