package main

import "fmt"

// sendItems sends each item on out, then closes out.
func sendItems(items []string, out chan<- string) {
	for _, item := range items {
		out <- item
	}
	close(out)
}

func main() {
	items := []string{"rice", "eggs", "tea", "bananas"}

	list := make(chan string)
	go sendItems(items, list)

	number := 1
	for item := range list {
		fmt.Printf("%d. %s\n", number, item)
		number++
	}
	fmt.Println("That is all")
}
