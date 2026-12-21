package main

import "fmt"

type rectangle struct {
	w int
	h int
}

func (r rectangle) area() int {
	return r.w * r.h
}

func (r rectangle) perimeter() int {
	return 2 * (r.w + r.h)
}

func (r rectangle) isSquare() bool {
	return r.w == r.h
}

func (r rectangle) show() {
	fmt.Printf("%dx%d: area %d, perimeter %d, square %v\n", r.w, r.h, r.area(), r.perimeter(), r.isSquare())
}

func main() {
	r1 := rectangle{w: 3, h: 4}
	r2 := rectangle{w: 5, h: 5}

	r1.show() // 3x4: area 12, perimeter 14, square false
	r2.show() // 5x5: area 25, perimeter 20, square true
}
