# Homework 26, problem 2 -- solution.
# Two Dog objects, each with its own name, bark() and __str__().
# Run with: python exercises/26/homework/solutions/02-dog.py

class Dog:
    def __init__(self, name):
        self.name = name

    def bark(self):
        print(f"{self.name}: Woof!")

    def __str__(self):
        return f"{self.name} the dog"


rex = Dog("Rex")
lassie = Dog("Lassie")

rex.bark()
lassie.bark()
print(rex)
print(lassie)
