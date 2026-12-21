# Homework 29, problem 2: Override.
#
# Change Car so that it overrides describe() and prints
# "<name> is a car." instead. Then make one Vehicle named "Cart" and one
# Car named "Beetle", and call describe() on both. The Vehicle must still
# say "vehicle".
#
# Run with: python exercises/29/homework/02-override.py

class Vehicle:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(f"{self.name} is a vehicle.")


class Car(Vehicle):
    pass


# Your code goes here:
