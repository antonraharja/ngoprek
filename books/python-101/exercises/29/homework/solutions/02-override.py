class Vehicle:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(f"{self.name} is a vehicle.")


class Car(Vehicle):
    def __init__(self, name):
        super().__init__(name)

    def describe(self):
        print(f"{self.name} is a car.")


Vehicle("Cart").describe()
Car("Beetle").describe()
