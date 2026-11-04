# Homework 22, challenge -- solution.

def reverse(lst):
    result = []
    for i in range(len(lst) - 1, -1, -1):
        result.append(lst[i])
    return result

fruits = ["apple", "banana", "cherry"]
print("Before: " + ", ".join(fruits))

reversed_fruits = reverse(fruits)
print("After:  " + ", ".join(reversed_fruits))
print("Orig:   " + ", ".join(fruits))
