# Chapter 29 example: a child __init__ without super().__init__().
# This file crashes on purpose: Animal's __init__ never runs.
# Run with: python exercises/29/04-forgot-super.py

class Animal:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(f"{self.name} is an animal.")


class Dog(Animal):
    def __init__(self, name, trick):
        self.trick = trick


rex = Dog("Rex", "roll over")
rex.describe()
