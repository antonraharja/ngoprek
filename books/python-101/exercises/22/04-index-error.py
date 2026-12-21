# Chapter 22 example: this program crashes on purpose.
#
# The list has three items, at positions 0, 1 and 2. Position 3 does
# not exist, so Python raises IndexError.
#
# Run with: python exercises/22/04-index-error.py

fruits = ["apple", "banana", "cherry"]
print(fruits[3])
