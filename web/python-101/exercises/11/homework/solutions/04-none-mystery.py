# Homework 11, challenge -- solution: The None mystery.
#
# The same variable holds None first and a string later, and type()
# shows the change.
#
# Run with: python exercises/11/homework/solutions/04-none-mystery.py

# None is Python's way of saying "there is no value here".
# It is not the same as 0, "" or False. Give a variable the value
# None when it has no real value yet, for example a treasure that
# has not been found.

treasure = None
print("Before:", type(treasure))

treasure = "Gold Coin"
print("After:", type(treasure))
