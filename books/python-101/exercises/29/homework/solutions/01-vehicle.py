# Homework 29, problem 1 -- solution.
# Car inherits everything; Truck adds its own attribute and calls super().__init__().
# Run with: python exercises/29/homework/solutions/01-vehicle.py

class Vehicle:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(f"{self.name} is a vehicle.")


class Car(Vehicle):
    pass


class Truck(Vehicle):
    def __init__(self, name, load):
        super().__init__(name)
        self.load = load

    def describe_load(self):
        print(f"{self.name} carries {self.load} tonnes.")


Car("Beetle").describe()

hauler = Truck("Hauler", 12)
hauler.describe()
hauler.describe_load()
