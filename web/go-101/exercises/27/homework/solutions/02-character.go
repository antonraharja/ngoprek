package main

import "fmt"

type character struct {
	name  string
	hp    int
	maxHP int
}

func newCharacter(name string, hp int) *character {
	return &character{name: name, hp: hp, maxHP: hp}
}

func (c *character) takeDamage(amount int) {
	c.hp = c.hp - amount
	if c.hp < 0 {
		c.hp = 0
	}
}

func (c *character) heal(amount int) {
	c.hp = c.hp + amount
	if c.hp > c.maxHP {
		c.hp = c.maxHP
	}
}

func (c *character) isAlive() bool {
	return c.hp > 0
}

func (c *character) report() {
	fmt.Printf("%s: %d / %d HP (alive: %v)\n", c.name, c.hp, c.maxHP, c.isAlive())
}

func (c *character) attack(target *character, amount int) {
	fmt.Printf("%s hits %s for %d.\n", c.name, target.name, amount)
	target.takeDamage(amount)
}

func main() {
	keiko := newCharacter("Keiko", 100)
	ogre := newCharacter("Ogre", 60)

	for keiko.isAlive() && ogre.isAlive() {
		keiko.attack(ogre, 25)
		if ogre.isAlive() {
			ogre.attack(keiko, 15)
		}
	}

	keiko.report() // Keiko: 70 / 100 HP (alive: true)
	ogre.report()  // Ogre: 0 / 60 HP (alive: false)
}
