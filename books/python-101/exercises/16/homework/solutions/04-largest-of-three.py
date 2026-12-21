# Homework 16, challenge -- solution: Largest of three.
#
# Run with: python exercises/16/homework/solutions/04-largest-of-three.py

a = 7
b = 12
c = 12

if a >= b and a >= c:
    print(a)
elif b >= c:
    print(b)
else:
    print(c)
