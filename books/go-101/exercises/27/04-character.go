// Chapter 27 example: a character that takes damage and heals.
// Run with: go run exercises/27/04-character.go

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

func main() {
	keiko := newCharacter("Keiko", 100)

	keiko.takeDamage(30)
	fmt.Println(keiko.hp) // 70

	keiko.heal(50)
	fmt.Println(keiko.hp) // 100

	fmt.Println(keiko.isAlive()) // true
}
