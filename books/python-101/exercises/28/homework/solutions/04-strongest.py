# Homework 28, problem 4 -- solution.
# Finds the hero with the most hp by keeping the best one so far.
# Run with: python exercises/28/homework/solutions/04-strongest.py

# A small Hero class (provided).
class Hero:
    def __init__(self, name, hp):
        self.name = name
        self.hp = hp
        self.max_hp = hp


party = [Hero("Ada", 100), Hero("Ben", 80), Hero("Cara", 120)]

strongest = party[0]
for h in party:
    if h.hp > strongest.hp:
        strongest = h
print(f"Strongest: {strongest.name}")
