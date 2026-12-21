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

func (p *point) move(dx float64, dy float64) {
	p.x = p.x + dx
	p.y = p.y + dy
}

func main() {
	a := point{x: 0, y: 0}
	b := point{x: 5, y: 5}

	steps := 0
	for a.distance(b) > 0 {
		a.move(1, 1)
		steps++
		fmt.Printf("step %d: (%v, %v), distance %.3f\n", steps, a.x, a.y, a.distance(b))
	}
	fmt.Printf("Reached b in %d steps.\n", steps)
}
