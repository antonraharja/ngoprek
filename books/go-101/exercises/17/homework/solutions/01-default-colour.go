package main

import "fmt"

func main() {
	fav := "" // try a real colour too

	colour := fav
	if colour == "" {
		colour = "blue"
	}

	fmt.Println("Your colour is " + colour)
}
