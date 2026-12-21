# Chapter 29 example: a child class that inherits everything from its parent.
# Dog has no __init__ of its own, so Dog("Rex") runs Animal's __init__.
# Run with: python exercises/29/01-animals.py

class Animal:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(f"{self.name} is an animal.")


class Dog(Animal):
    def fetch(self):
        print(f"{self.name} fetches the ball.")


class Fish(Animal):
    pass


rex = Dog("Rex")
rex.describe()
rex.fetch()

nemo = Fish("Nemo")
nemo.describe()

# Try this: add a Cat class that inherits from Animal and has a meow()
# method that prints "<name>: Meow." Make one cat and call describe()
# and meow() on it.
