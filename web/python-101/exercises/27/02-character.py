# Chapter 27 example: a Character class that keeps hp between 0 and max_hp.
# Run with: python exercises/27/02-character.py

class Character:
    def __init__(self, name, hp):
        self.name = name
        self.hp = hp
        self.max_hp = hp

    def take_damage(self, amount):
        self.hp = self.hp - amount
        if self.hp < 0:
            self.hp = 0

    def heal(self, amount):
        self.hp = self.hp + amount
        if self.hp > self.max_hp:
            self.hp = self.max_hp

    def is_alive(self):
        return self.hp > 0


c = Character("Keiko", 100)
c.take_damage(30)
print(c.hp)
c.heal(50)
print(c.hp)
print(c.is_alive())

# Try this: create a second character, Bo, with 40 hp. Damage Bo by 50.
# Print both characters' hp and is_alive(). Is Keiko affected?
