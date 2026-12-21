package main

import "fmt"

func main() {
	height := 6

	for row := 1; row <= height; row++ {
		line := ""
		for space := 1; space <= height-row; space++ {
			line += " "
		}
		for star := 1; star <= row; star++ {
			line += "*"
		}
		fmt.Println(line)
	}
}
