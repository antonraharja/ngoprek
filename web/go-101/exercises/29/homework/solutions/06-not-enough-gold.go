package main

import "fmt"

type goldError struct {
	need int
}

func (e goldError) Error() string {
	return "not enough gold"
}

func buy(gold int, price int) (int, error) {
	if gold < price {
		return gold, goldError{need: price - gold}
	}
	return gold - price, nil
}

func tryBuy(gold int) {
	left, err := buy(gold, 50)
	if err != nil {
		short, ok := err.(goldError)
		if ok {
			fmt.Printf("You need %d more gold.\n", short.need)
		} else {
			fmt.Println("Error:", err)
		}
		return
	}
	fmt.Printf("Bought. %d gold left.\n", left)
}

func main() {
	tryBuy(30) // You need 20 more gold.
	tryBuy(80) // Bought. 30 gold left.
}
