// Homework 27, problem 2: Character.
//
// The character struct, newCharacter, takeDamage, heal and isAlive from the
// chapter are provided. Add two methods with pointer receivers:
//   report()                            -- prints "<name>: <hp> / <maxHP> HP (alive: <true or false>)"
//   attack(target *character, amount int) -- prints "<name> hits <target's name> for <amount>."
//                                          and makes the target take that damage
//
// Then run a fight between keiko and ogre. Each round, keiko attacks the ogre
// for 25. If the ogre is still alive, it attacks keiko for 15. Keep going for as
// long as both are alive. At the end, report both.
//
// Run with: go run exercises/27/homework/02-character.go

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

// TODO: define report and attack here, outside main.

func main() {
	keiko := newCharacter("Keiko", 100)
	ogre := newCharacter("Ogre", 60)

	// TODO: write the fight here, in place of this placeholder line:
	fmt.Println("TODO: replace this line", keiko.name, ogre.name)
}
