class Vehicle:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(self.name + " is a vehicle.")


class Car(Vehicle):
    def describe(self):
        super().describe()
        print("  It has four wheels.")


Car("Beetle").describe()
