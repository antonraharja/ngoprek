# Homework 28, problem 4: Strongest hero.
#
# Create a party of three heroes. Loop over the party and print the name
# of the hero with the most hp, like: Strongest: Cara
# Remember the best hero so far and replace it when you find a stronger one.
#
# Run with: python exercises/28/homework/04-strongest.py

# A small Hero class (provided).
class Hero:
    def __init__(self, name, hp):
        self.name = name
        self.hp = hp
        self.max_hp = hp


# Your code goes here:
