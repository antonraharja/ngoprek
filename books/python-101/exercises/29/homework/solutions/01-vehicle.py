class Vehicle:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(self.name + " is a vehicle.")


class Car(Vehicle):
    pass


Car("Beetle").describe()
