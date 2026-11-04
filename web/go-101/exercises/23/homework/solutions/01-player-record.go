package main

import (
	"fmt"
	"slices"
)

func main() {
	player := map[string]string{
		"name":  "Keiko",
		"class": "Mage",
		"level": "7",
		"alive": "true",
	}

	keys := []string{}
	for key := range player {
		keys = append(keys, key)
	}
	slices.Sort(keys)

	for _, key := range keys {
		fmt.Println(key, player[key])
	}
}
