package main

import "fmt"

type vehicle struct {
	name string
}

func (v vehicle) String() string {
	return fmt.Sprintf("%s, a vehicle", v.name)
}

type car struct {
	vehicle
	seats int
}

func (c car) String() string {
	return fmt.Sprintf("%s with %d seats", c.vehicle.String(), c.seats)
}

func main() {
	bike := vehicle{name: "Bike"}
	beetle := car{vehicle: vehicle{name: "Beetle"}, seats: 4}

	fmt.Println(bike)   // Bike, a vehicle
	fmt.Println(beetle) // Beetle, a vehicle with 4 seats
}
