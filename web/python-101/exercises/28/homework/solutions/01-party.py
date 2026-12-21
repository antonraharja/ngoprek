# Homework 28, problem 1 -- solution.
# A list of three Hero objects, printed one per line.
# Run with: python exercises/28/homework/solutions/01-party.py

# A small Hero class (provided).
class Hero:
    def __init__(self, name, hp):
        self.name = name
        self.hp = hp
        self.max_hp = hp


party = [
    Hero("Ada", 100),
    Hero("Ben", 80),
    Hero("Cara", 120),
]

for h in party:
    print(f"{h.name}: {h.hp} HP")
