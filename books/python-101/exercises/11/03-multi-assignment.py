# Chapter 11 example: several names on one line, and the swap trick.
#
# Run with: python exercises/11/03-multi-assignment.py

name, level = "Keiko", 7
print(name, level)

a, b = 1, 2
a, b = b, a
print(a, b)
