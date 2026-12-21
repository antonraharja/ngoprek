# Homework 21a, problem 1 -- solution: Swap.
#
# Run with: python exercises/21/homework/solutions/04-swap.py

def swap(a, b):
    return b, a

x = 1
y = 2

print(f"Before: x={x} y={y}")
x, y = swap(x, y)
print(f"After:  x={x} y={y}")
