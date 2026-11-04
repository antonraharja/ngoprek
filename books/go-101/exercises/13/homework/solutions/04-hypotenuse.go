package main

import (
	"fmt"
	"math"
)

func main() {
	a := 3
	b := 4

	c := math.Sqrt(float64(a*a + b*b))

	fmt.Println("a =", a)
	fmt.Println("b =", b)
	fmt.Printf("c = %.2f\n", c)
}
