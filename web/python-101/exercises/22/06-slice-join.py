# Chapter 22a example: slicing a list and joining it into one string.
#
# Run with: python exercises/22/06-slice-join.py

letters = ["a", "b", "c", "d", "e"]

print(letters[1:3])
print(letters[:2])
print(letters[2:])
print(letters[-2:])
print(letters[::-1])

print(", ".join(letters))
print(" - ".join(letters))
print("".join(letters))
