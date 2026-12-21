# Homework 13, problem 3 -- solution: Roll two dice.
#
# Rolls two six-sided dice separately and prints both and the total.
#
# Run with: python exercises/13/homework/solutions/03-roll-two-dice.py

import random

die1 = random.randint(1, 6)
die2 = random.randint(1, 6)
total = die1 + die2

print(f"Die 1: {die1}")
print(f"Die 2: {die2}")
print(f"Total: {total}")
