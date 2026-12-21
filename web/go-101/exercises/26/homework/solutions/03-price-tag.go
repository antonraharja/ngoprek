package main

import "fmt"

type item struct {
	name  string
	price int
}

func (it item) label() string {
	return fmt.Sprintf("%s: %d gold", it.name, it.price)
}

func (it item) withDiscount(percent int) item {
	it.price = it.price - it.price*percent/100
	return it
}

func main() {
	sword := item{name: "sword", price: 50}
	sale := sword.withDiscount(20)

	fmt.Println(sword.label()) // sword: 50 gold
	fmt.Println(sale.label())  // sword: 40 gold
}
