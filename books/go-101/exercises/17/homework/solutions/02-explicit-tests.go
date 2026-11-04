package main

import "fmt"

func main() {
	count := 0
	name := ""
	isReady := false
	greeting := "hi"
	level := 1

	fmt.Println(count, count != 0)
	fmt.Printf("%q %v\n", name, name != "")
	fmt.Println(isReady, isReady)
	fmt.Printf("%q %v\n", greeting, greeting != "")
	fmt.Println(level, level != 0)
}
