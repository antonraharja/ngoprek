package main

import "fmt"

type vehicle struct {
	name string
}

func (v vehicle) describe() {
	fmt.Printf("%s is a vehicle.\n", v.name)
}

func (v vehicle) intro() {
	fmt.Printf("Here comes %s.\n", v.name)
	v.describe()
}

type car struct {
	vehicle
	doors int
}

func (c car) describe() {
	fmt.Printf("%s is a car with %d doors.\n", c.name, c.doors)
}

func main() {
	cart := vehicle{name: "Cart"}
	beetle := car{vehicle: vehicle{name: "Beetle"}, doors: 2}

	cart.describe()   // Cart is a vehicle.
	beetle.describe() // Beetle is a car with 2 doors.

	cart.intro()
	// intro is promoted from vehicle. Inside it, v is the vehicle inside the
	// car, so v.describe() is vehicle's describe: "Beetle is a vehicle."
	beetle.intro()
}
