# Homework 28, problem 3: Who is hurt?
#
# Create a party of three heroes. Lower one hero's hp so that someone is
# hurt. Then loop over the party and print the name of every hero whose
# hp is below their max_hp, like: Ben is hurt.
#
# Run with: python exercises/28/homework/03-who-is-hurt.py

# A small Hero class (provided).
class Hero:
    def __init__(self, name, hp):
        self.name = name
        self.hp = hp
        self.max_hp = hp


# Your code goes here:
