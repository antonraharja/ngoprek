// Chapter 27 example: a point with a pointer receiver.
// Run with: go run exercises/27/03-point.go

package main

import (
	"fmt"
	"math"
)

type point struct {
	x float64
	y float64
}

func (p *point) distance(other point) float64 {
	dx := p.x - other.x
	dy := p.y - other.y
	return math.Sqrt(dx*dx + dy*dy)
}

func main() {
	a := point{x: 0, y: 0}
	b := point{x: 3, y: 4}
	fmt.Println(a.distance(b)) // 5

	// Try this: add a method move(dx float64, dy float64) with a pointer
	// receiver, call it on a, and print a.distance(b) again.
}
