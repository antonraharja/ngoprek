# Homework 28, problem 1: A party of heroes.
#
# Create a list called party with three heroes, each with a different
# name and hp. Then loop over the list and print each hero's name and hp
# on its own line, like: Ada: 100 HP
#
# Run with: python exercises/28/homework/01-party.py

# A small Hero class (provided).
class Hero:
    def __init__(self, name, hp):
        self.name = name
        self.hp = hp
        self.max_hp = hp


# Your code goes here:
