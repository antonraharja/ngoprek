package main

import "fmt"

type hero struct {
	name  string
	hp    int
	maxHP int
}

func newHero(name string, hp int) hero {
	return hero{name: name, hp: hp, maxHP: hp}
}

// takeDamage lowers hp by amount, but never below 0.
func (h *hero) takeDamage(amount int) {
	h.hp = h.hp - amount
	if h.hp < 0 {
		h.hp = 0
	}
}

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}
	damage := []int{0, 100, 30}

	for i := range party {
		party[i].takeDamage(damage[i])
	}

	for _, h := range party {
		if h.hp == 0 {
			fmt.Printf("%s is down.\n", h.name) // Ben is down.
		} else if h.hp < h.maxHP {
			fmt.Printf("%s is hurt: %d / %d HP\n", h.name, h.hp, h.maxHP) // Cara is hurt: 90 / 120 HP
		}
	}
}
