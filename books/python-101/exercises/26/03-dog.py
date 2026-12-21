# Chapter 26 example: a Dog with two attributes and a method.
# Each bark() uses up one bark; after that the dog is hoarse.
# Run with: python exercises/26/03-dog.py

class Dog:
    def __init__(self, name, barks_left):
        self.name = name
        self.barks_left = barks_left

    def bark(self):
        if self.barks_left <= 0:
            print(f"{self.name} is hoarse.")
            return
        print(f"{self.name}: Woof!")
        self.barks_left = self.barks_left - 1


dog = Dog("Rex", 3)
dog.bark()
dog.bark()
dog.bark()
dog.bark()

# Try this: create a second dog with a different name and 1 bark.
# Make it bark twice. Does Rex's count change?
