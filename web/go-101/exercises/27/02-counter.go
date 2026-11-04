// Chapter 27 example: a method with a pointer receiver changes the original.
// Run with: go run exercises/27/02-counter.go

package main

import "fmt"

type counter struct {
	count int
}

func (c *counter) step() {
	c.count = c.count + 1
}

func main() {
	c := counter{}
	c.step()
	c.step()
	c.step()
	fmt.Println(c.count) // 3
}
