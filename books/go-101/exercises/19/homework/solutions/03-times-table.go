package main

import (
	"fmt"
	"strconv"
)

func main() {
	for row := 1; row <= 5; row++ {
		line := ""
		for col := 1; col <= row; col++ {
			line += strconv.Itoa(row*col) + "\t"
		}
		fmt.Println(line)
	}
}
