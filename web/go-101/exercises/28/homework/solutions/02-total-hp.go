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

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}
	party[2].hp = 70 // Cara took 50 damage

	total := 0
	totalMax := 0
	for _, h := range party {
		total = total + h.hp
		totalMax = totalMax + h.maxHP
	}
	percent := total * 100 / totalMax
	fmt.Printf("Party HP: %d / %d, %d percent\n", total, totalMax, percent) // Party HP: 250 / 300, 83 percent
}
