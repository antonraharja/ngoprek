# Homework 20, problem 3 -- solution: First big square.
#
# Run with: python exercises/20/homework/solutions/03-first-big.py

first = None
for i in range(1, 101):
    if i * i > 200:
        first = i
        break
print(first)
