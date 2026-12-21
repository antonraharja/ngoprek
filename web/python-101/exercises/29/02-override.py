# Chapter 29 example: overriding a parent method, and extending it with super().
# Run with: python exercises/29/02-override.py

class Animal:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(f"{self.name} is an animal.")


class Dog(Animal):
    def describe(self):
        print(f"{self.name} is a dog.")


class Cat(Animal):
    def describe(self):
        super().describe()
        print("  It is also a cat.")


Animal("Thing").describe()
Dog("Rex").describe()
Cat("Tom").describe()

# Try this: add a Bird class whose describe() first runs Animal's
# describe() and then prints "  It can fly."
