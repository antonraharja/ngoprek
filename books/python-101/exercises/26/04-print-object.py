# Chapter 26 example: what print() shows for an object.
# Without a __str__ method, print() shows the class name and an address.
# Run with: python exercises/26/04-print-object.py

class Dog:
    def __init__(self, name, barks_left):
        self.name = name
        self.barks_left = barks_left


rex = Dog("Rex", 3)
print(rex)

# Try this: add a __str__(self) method to Dog that returns
# f"{self.name} ({self.barks_left} barks left)", then run the file again.
