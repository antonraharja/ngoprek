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

	fmt.Print("Which table? ")
	text, _ := reader.ReadString('\n')
	n, _ := strconv.Atoi(strings.TrimSpace(text))

	for i := 1; i <= 12; i++ {
		fmt.Printf("%d * %d = %d\n", n, i, n*i)
	}
}
