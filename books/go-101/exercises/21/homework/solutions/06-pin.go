package main

import (
	"errors"
	"fmt"
	"strconv"
)

func checkPIN(pin string) error {
	if len(pin) != 4 {
		return fmt.Errorf("PIN must have 4 digits, not %d", len(pin))
	}
	_, err := strconv.Atoi(pin)
	if err != nil {
		return errors.New("PIN must contain only digits")
	}
	return nil
}

func report(pin string) {
	err := checkPIN(pin)
	if err != nil {
		fmt.Printf("%s: %v\n", pin, err)
		return
	}
	fmt.Printf("%s: OK\n", pin)
}

func main() {
	report("1234") // 1234: OK
	report("12")   // 12: PIN must have 4 digits, not 2
	report("12ab") // 12ab: PIN must contain only digits
}
