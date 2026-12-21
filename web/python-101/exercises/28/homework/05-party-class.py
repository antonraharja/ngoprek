# Homework 28, challenge: A Party class.
#
# Build a Party class that owns a list of Hero objects:
#   Party()            -- starts with an empty list self.heroes
#   add(hero)          -- adds a hero to the list
#   total_hp()         -- returns the sum of all heroes' hp
#   remove_fallen()    -- removes every hero whose hp is 0
#   names()            -- returns a list of the heroes' names
#
# Add four heroes, set two of them to hp 0 (one of them first in the
# list), call remove_fallen(), then print names() and total_hp().
# Do not remove from a list while looping over it.
#
# Run with: python exercises/28/homework/05-party-class.py

# A small Hero class (provided).
class Hero:
    def __init__(self, name, hp):
        self.name = name
        self.hp = hp
        self.max_hp = hp


# Your code goes here:
