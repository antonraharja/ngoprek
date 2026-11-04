package main

import "fmt"

type health struct {
	current   int
	maxHealth int
}

func newHealth(maxHealth int) (*health, error) {
	if maxHealth <= 0 {
		return nil, fmt.Errorf("the maximum %d is not above 0", maxHealth)
	}
	return &health{current: maxHealth, maxHealth: maxHealth}, nil
}

func (h *health) heal(n int) error {
	if n < 0 {
		return fmt.Errorf("cannot heal by %d", n)
	}
	h.current = h.current + n
	if h.current > h.maxHealth {
		h.current = h.maxHealth
	}
	return nil
}

func (h *health) damage(n int) error {
	if n < 0 {
		return fmt.Errorf("cannot damage by %d", n)
	}
	h.current = h.current - n
	if h.current < 0 {
		h.current = 0
	}
	return nil
}

func (h *health) get() int {
	return h.current
}

// check prints an error, if there is one.
func check(err error) {
	if err != nil {
		fmt.Println("Error:", err)
	}
}

func main() {
	_, err := newHealth(0)
	fmt.Println(err) // the maximum 0 is not above 0

	h, err := newHealth(100)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}

	check(h.damage(30))
	fmt.Println(h.get()) // 70

	check(h.heal(1000))
	fmt.Println(h.get()) // 100

	check(h.damage(9999))
	fmt.Println(h.get()) // 0

	check(h.heal(-5))    // Error: cannot heal by -5
	fmt.Println(h.get()) // 0
}
