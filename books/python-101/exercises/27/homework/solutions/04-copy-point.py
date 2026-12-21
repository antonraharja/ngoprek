# Homework 27, challenge -- solution.
# q = p gives a second name for the same object; p.copy() makes a new one.
# Run with: python exercises/27/homework/solutions/04-copy-point.py

class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def copy(self):
        return Point(self.x, self.y)


p = Point(1, 2)
q = p
q.x = 10
print(p.x, q.x)

r = p.copy()
r.x = 20
print(p.x, r.x)

print(p is q)
print(p is r)

# q = p creates no object: p and q are two names for one Point.
# copy() calls Point(...), which creates a second, separate Point.
