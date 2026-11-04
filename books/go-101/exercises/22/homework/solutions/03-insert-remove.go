package main

import "fmt"

func show(label string, items []string) {
	fmt.Printf("%-18s %v\n", label, items)
}

func main() {
	items := []string{"apple", "banana", "cherry"}

	show("Start", items)

	items = append(items, "date")
	show("After append", items)

	items = append([]string{"apricot"}, items...)
	show("After insert at 0", items)

	items = items[:len(items)-1]
	show("After remove last", items)

	items = append(items[:1], items[2:]...)
	show("After remove at 1", items)
}
