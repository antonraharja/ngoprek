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

	best := 0 // position of the strongest hero so far
	for i := range party {
		if party[i].hp > party[best].hp {
			best = i
		}
	}
	fmt.Printf("Strongest: %s\n", party[best].name) // Strongest: Cara

	party[best].takeDamage(50)

	for _, h := range party {
		fmt.Printf("%s: %d / %d HP\n", h.name, h.hp, h.maxHP)
	}
}
