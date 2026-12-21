# Homework 29, problem 3 -- solution.
# Car's describe() runs Vehicle's describe() first, then adds a line.
# Run with: python exercises/29/homework/solutions/03-extend.py

class Vehicle:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(f"{self.name} is a vehicle.")


class Car(Vehicle):
    def describe(self):
        super().describe()
        print("  It has four wheels.")


Car("Beetle").describe()
