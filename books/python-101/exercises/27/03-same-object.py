# Chapter 27 example: two instances are separate; b = a is not a copy.
# Run with: python exercises/27/03-same-object.py

class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y


a = Point(1, 2)
b = Point(1, 2)
b.x = 99
print(a.x, b.x)

c = a
c.x = 50
print(a.x, c.x)
print(a is c)
print(a is b)
