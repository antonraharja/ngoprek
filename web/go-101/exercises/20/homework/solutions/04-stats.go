package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	reader := bufio.NewReader(os.Stdin)

	count := 0
	largestEven := 0
	foundEven := false

	for {
		fmt.Print("Number, or done: ")
		text, _ := reader.ReadString('\n')
		answer := strings.TrimSpace(text)
		if answer == "done" {
			break
		}

		n, _ := strconv.Atoi(answer)
		count++

		if n%2 == 0 {
			if !foundEven || n > largestEven {
				largestEven = n
				foundEven = true
			}
		}
	}

	fmt.Println(count, "numbers entered")
	if foundEven {
		fmt.Println("Largest even:", largestEven)
	} else {
		fmt.Println("No even numbers.")
	}
}
