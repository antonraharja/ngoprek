# Homework 26, problem 2 -- solution.

class Dog:
    def __init__(self, name):
        self.name = name

    def bark(self):
        print(f"{self.name}: Woof!")

rex = Dog("Rex")
lassie = Dog("Lassie")

rex.bark()
lassie.bark()
