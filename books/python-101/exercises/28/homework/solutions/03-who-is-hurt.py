# Homework 28, problem 3 -- solution.
# Prints every hero whose hp is below max_hp.
# Run with: python exercises/28/homework/solutions/03-who-is-hurt.py

# A small Hero class (provided).
class Hero:
    def __init__(self, name, hp):
        self.name = name
        self.hp = hp
        self.max_hp = hp


party = [Hero("Ada", 100), Hero("Ben", 80), Hero("Cara", 120)]
party[1].hp = 30

for h in party:
    if h.hp < h.max_hp:
        print(f"{h.name} is hurt.")
