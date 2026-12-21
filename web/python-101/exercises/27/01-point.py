# Chapter 27 example: a Point class with a distance() method.
# distance() takes a second Point and uses both objects' attributes.
# Run with: python exercises/27/01-point.py

import math


class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def distance(self, other):
        dx = self.x - other.x
        dy = self.y - other.y
        return math.sqrt(dx * dx + dy * dy)


a = Point(0, 0)
b = Point(3, 4)
print(a.distance(b))

# Try this: add a method describe(self) that prints the point as
# "Point at (x, y)". Call it on a and on b.
