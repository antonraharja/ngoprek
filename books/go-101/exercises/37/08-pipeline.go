// Chapter 37 example: a pipeline of three stages joined by channels.
// Run with: go run exercises/37/08-pipeline.go

package main

import "fmt"

// generate sends each number, then closes out.
func generate(numbers []int, out chan<- int) {
	for _, n := range numbers {
		out <- n
	}
	close(out)
}

// square receives numbers from in, and sends their squares to out.
func square(in <-chan int, out chan<- int) {
	for n := range in {
		out <- n * n
	}
	close(out)
}

func main() {
	numbers := make(chan int)
	squares := make(chan int)

	go generate([]int{1, 2, 3, 4, 5}, numbers)
	go square(numbers, squares)

	sum := 0
	for s := range squares {
		fmt.Println(s)
		sum += s
	}
	fmt.Println("Sum:", sum)

	// Try this: add a stage, addOne, between square and main, that adds 1
	// to every number. It needs a third channel.
}
