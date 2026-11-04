package main

import "fmt"

func main() {
	a := ""
	b := ""
	c := "third"

	switch {
	case a != "":
		fmt.Println(a)
	case b != "":
		fmt.Println(b)
	case c != "":
		fmt.Println(c)
	default:
		fmt.Println("none")
	}
}
