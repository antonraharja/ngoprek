# Homework 20, problem 3 -- solution: First common multiple.
#
# Run with: python exercises/20/homework/solutions/03-first-big.py

first = None
for i in range(1, 101):
    if i % 6 == 0 and i % 8 == 0:
        first = i
        break
print(first)
