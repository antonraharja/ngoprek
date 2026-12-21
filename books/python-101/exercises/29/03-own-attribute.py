# Chapter 29 example: a child class with an attribute of its own.
# Dog's __init__ calls super().__init__(name) so Animal can set self.name.
# Run with: python exercises/29/03-own-attribute.py

class Animal:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(f"{self.name} is an animal.")


class Dog(Animal):
    def __init__(self, name, trick):
        super().__init__(name)
        self.trick = trick

    def show_trick(self):
        print(f"{self.name} can {self.trick}.")


rex = Dog("Rex", "roll over")
rex.describe()
rex.show_trick()

# Try this: make a second dog with a different trick and call both
# methods on it.
