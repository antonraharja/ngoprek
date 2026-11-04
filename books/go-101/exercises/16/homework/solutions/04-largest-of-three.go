package main

import "fmt"

func main() {
	a := 7
	b := 12
	c := 12

	if a >= b && a >= c {
		fmt.Println(a)
	} else if b >= c {
		fmt.Println(b)
	} else {
		fmt.Println(c)
	}
}
