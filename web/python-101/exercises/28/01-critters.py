# Chapter 28 example: a list of objects, each acting on its own data.
# Run with: python exercises/28/01-critters.py

class Critter:
    def __init__(self, name, energy):
        self.name = name
        self.energy = energy

    def play(self):
        self.energy = self.energy - 1
        print(f"{self.name} plays. Energy: {self.energy}")

    def is_tired(self):
        return self.energy <= 0


critters = [
    Critter("Spark", 3),
    Critter("Bolt", 2),
    Critter("Nova", 1),
]

for c in critters:
    c.play()

# Try this: add a second loop below that makes each critter play again.
# Then count how many critters are tired and print the count.
