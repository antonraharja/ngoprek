package main

import "fmt"

type counter struct {
	count int
}

func (c *counter) increment() {
	c.count = c.count + 1
}

func (c *counter) get() int {
	return c.count
}

func (c *counter) reset() {
	c.count = 0
}

func main() {
	c := counter{}
	c.increment()
	c.increment()
	c.increment()
	fmt.Println(c.get()) // 3

	c.reset()
	fmt.Println(c.get()) // 0
}
