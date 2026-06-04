class Vehicle:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(self.name + " is a vehicle.")


class Car(Vehicle):
    def describe(self):
        print(self.name + " is a car.")


Vehicle("Cart").describe()
Car("Beetle").describe()
