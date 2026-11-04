package main

import "fmt"

func main() {
	first := -1
	for i := 1; i <= 100; i++ {
		if i*i > 200 {
			first = i
			break
		}
	}
	fmt.Println(first)
}
