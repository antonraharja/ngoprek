# Chapter 15 example: read a number with input() and int().
#
# Typing something that is not a whole number crashes the program
# with a ValueError.
#
# Run with: python exercises/15/03-read-number.py

text = input("Enter a number: ")
n = int(text)
print(f"Twice that is {n * 2}")
