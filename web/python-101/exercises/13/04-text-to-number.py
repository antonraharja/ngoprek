# Chapter 13 example: turning text into a number, and a float into an int.
#
# The last line crashes on purpose with a ValueError: "3.5" is not
# text for a whole number.
#
# Run with: python exercises/13/04-text-to-number.py

text = "42"
n = int(text)
print(n + 1)

print(float("3.14") * 2)
print(int(3.7))
print(int(float("3.5")))

print(int("3.5"))
