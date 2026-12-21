# Homework 29, problem 2 -- solution.
# Car overrides describe(); a plain Vehicle still uses the original.
# Run with: python exercises/29/homework/solutions/02-override.py

class Vehicle:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(f"{self.name} is a vehicle.")


class Car(Vehicle):
    def describe(self):
        print(f"{self.name} is a car.")


Vehicle("Cart").describe()
Car("Beetle").describe()
