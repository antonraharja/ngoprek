# Homework 13, challenge -- solution: Hypotenuse.
#
# Computes the long side of a right triangle and prints it with two
# decimals.
#
# Run with: python exercises/13/homework/solutions/04-hypotenuse.py

import math

a = 3
b = 4

c = math.sqrt(a ** 2 + b ** 2)

print(f"a = {a}")
print(f"b = {b}")
print(f"c = {c:.2f}")
