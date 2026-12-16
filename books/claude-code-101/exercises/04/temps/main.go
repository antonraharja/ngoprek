// Command temps converts temperatures between Celsius and Fahrenheit.
//
//	go run . 21.5C
//	go run . 70F
package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	if len(os.Args) != 2 {
		fmt.Fprintln(os.Stderr, "usage: temps <number>C | <number>F")
		os.Exit(2)
	}
	out, err := convert(os.Args[1])
	if err != nil {
		fmt.Fprintln(os.Stderr, "temps:", err)
		os.Exit(1)
	}
	fmt.Println(out)
}

func convert(arg string) (string, error) {
	arg = strings.ToUpper(strings.TrimSpace(arg))
	if len(arg) < 2 {
		return "", fmt.Errorf("%q: want a number followed by C or F", arg)
	}
	unit := arg[len(arg)-1]
	v, err := strconv.ParseFloat(arg[:len(arg)-1], 64)
	if err != nil {
		return "", fmt.Errorf("%q: %w", arg, err)
	}
	switch unit {
	case 'C':
		return fmt.Sprintf("%.1fF", v*9/5+32), nil
	case 'F':
		return fmt.Sprintf("%.1fC", (v-32)*5/9), nil
	}
	return "", fmt.Errorf("%q: unit must be C or F", arg)
}
