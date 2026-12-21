package main

import "fmt"

type vehicle struct {
	name string
	km   int
}

func (v *vehicle) describe() {
	fmt.Printf("%s has driven %d km.\n", v.name, v.km)
}

func (v *vehicle) drive(km int) {
	v.km = v.km + km
}

type car struct {
	vehicle
}

func main() {
	beetle := car{vehicle: vehicle{name: "Beetle"}}
	beetle.describe() // Beetle has driven 0 km.

	beetle.drive(120)
	beetle.drive(30)
	beetle.describe()      // Beetle has driven 150 km.
	fmt.Println(beetle.km) // 150
}
