# Homework 21, problem 3 -- solution: Clamp.
#
# Run with: python exercises/21/homework/solutions/03-clamp.py

def clamp(x, lo, hi):
    if x < lo:
        return lo
    if x > hi:
        return hi
    return x

print(clamp(5, 0, 10))
print(clamp(-3, 0, 10))
print(clamp(99, 0, 10))
