# Chapter 27 example: a list written in the class body is shared by
# every instance. This file shows the bug.
# Run with: python exercises/27/04-shared-list.py

class Team:
    members = []

    def __init__(self, name):
        self.name = name

    def add(self, person):
        self.members.append(person)


red = Team("Red")
blue = Team("Blue")
red.add("Ada")
blue.add("Ben")
print(red.members)
print(blue.members)

# Try this: fix the bug. Remove members = [] from the class body and
# create the list in __init__ with self.members = [] instead. Run again.
