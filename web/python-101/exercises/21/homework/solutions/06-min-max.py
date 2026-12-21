# Homework 21a, problem 2 -- solution: Smallest and largest.
#
# Run with: python exercises/21/homework/solutions/06-min-max.py

def smallest_and_largest(a, b, c):
    smallest = a
    if b < smallest:
        smallest = b
    if c < smallest:
        smallest = c

    largest = a
    if b > largest:
        largest = b
    if c > largest:
        largest = c

    return smallest, largest

low, high = smallest_and_largest(7, 2, 9)
print(f"Smallest: {low}")
print(f"Largest: {high}")

low, high = smallest_and_largest(5, 5, 1)
print(f"Smallest: {low}")
print(f"Largest: {high}")
