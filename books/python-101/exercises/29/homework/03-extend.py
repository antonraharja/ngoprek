# Homework 29, problem 3: Extend the parent.
#
# Change Car so that its describe() first calls super().describe() and
# then prints "  It has four wheels." Make a Car named "Beetle" and call
# describe(). Both lines must appear.
#
# Run with: python exercises/29/homework/03-extend.py

class Vehicle:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(f"{self.name} is a vehicle.")


class Car(Vehicle):
    pass


# Your code goes here:
