package main

import "fmt"

func main() {
	for row := 1; row <= 3; row++ {
		line := ""
		for col := 1; col <= 5; col++ {
			line += "#"
		}
		fmt.Println(line)
	}
}
