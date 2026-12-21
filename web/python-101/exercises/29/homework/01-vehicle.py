# Homework 29, problem 1: Vehicle, Car and Truck.
#
# Vehicle and Car are provided. Car's body is only pass, so it inherits
# everything from Vehicle.
#
# 1. Make a Car named "Beetle" and call describe() on it.
# 2. Add a Truck class that inherits from Vehicle and has its own
#    attribute load (in tonnes). Its __init__(self, name, load) calls
#    super().__init__(name) and then stores load. Add a method
#    describe_load() that prints "<name> carries <load> tonnes."
# 3. Make a Truck named "Hauler" with load 12 and call describe() and
#    describe_load() on it.
#
# Run with: python exercises/29/homework/01-vehicle.py

class Vehicle:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(f"{self.name} is a vehicle.")


class Car(Vehicle):
    pass


# Your code goes here:
