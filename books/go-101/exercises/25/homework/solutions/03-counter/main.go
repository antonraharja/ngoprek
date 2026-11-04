package main

import (
	"fmt"

	"countermodule/counter"
)

func main() {
	counter.Increment()
	counter.Increment()
	counter.Increment()
	fmt.Println(counter.Get()) // 3

	counter.Reset()
	fmt.Println(counter.Get()) // 0
}
