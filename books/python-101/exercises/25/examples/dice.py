# Chapter 25 example: a module that can also be run on its own.
#
# Run with: python exercises/25/examples/dice.py
# game.py in this folder imports it.

import random

def roll():
    return random.randint(1, 6)

def roll_two():
    return roll() + roll()

if __name__ == "__main__":
    # These lines run only when this file is the one you ran.
    print("Testing dice.py")
    print("One die:", roll())
    print("Two dice:", roll_two())
