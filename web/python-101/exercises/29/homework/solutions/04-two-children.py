# Homework 29, challenge -- solution.
# Bird and Fish each override move(); one loop calls the right version.
# Run with: python exercises/29/homework/solutions/04-two-children.py

class Animal:
    def __init__(self, name):
        self.name = name

    def move(self):
        print(f"{self.name} moves.")


class Bird(Animal):
    def move(self):
        print(f"{self.name} flies.")


class Fish(Animal):
    def move(self):
        print(f"{self.name} swims.")


creatures = [Bird("Robin"), Fish("Nemo")]
for c in creatures:
    c.move()
