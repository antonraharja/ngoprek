# Homework 28, problem 2: Total HP.
#
# Create the same party of three heroes as in Problem 1. Use the
# accumulate pattern (Chapter 20) to add up everyone's hp, then print
# the total, like: Team HP: 300
#
# Run with: python exercises/28/homework/02-total-hp.py

# A small Hero class (provided).
class Hero:
    def __init__(self, name, hp):
        self.name = name
        self.hp = hp
        self.max_hp = hp


# Your code goes here:
