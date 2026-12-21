# Homework 22a, challenge -- solution: Reverse a list.
#
# Run with: python exercises/22/homework/solutions/04-reverse.py

def reverse(lst):
    result = []
    for item in lst:
        result.insert(0, item)
    return result

fruits = ["apple", "banana", "cherry"]
print("Original:", fruits)

backwards = reverse(fruits)
print("Reversed:", backwards)
print("Original:", fruits)
print("Check:   ", fruits[::-1])
