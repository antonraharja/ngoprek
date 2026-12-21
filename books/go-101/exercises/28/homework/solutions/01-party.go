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

func (h hero) line() string {
	return fmt.Sprintf("%s (%d HP)", h.name, h.hp)
}

func rollCall(party []hero) {
	for i, h := range party {
		fmt.Printf("%d. %s\n", i+1, h.line())
	}
}

func main() {
	party := []hero{
		newHero("Ada", 100),
		newHero("Ben", 80),
		newHero("Cara", 120),
	}
	rollCall(party)

	party = append(party, newHero("Dan", 90))
	fmt.Println("Dan joins the party.")
	rollCall(party)
}
