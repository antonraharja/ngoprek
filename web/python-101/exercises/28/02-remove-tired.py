# Chapter 28 example: removing objects from a list.
# Part 1 shows the bug (removing while looping); parts 2 and 3 are fixes.
# Run with: python exercises/28/02-remove-tired.py

class Critter:
    def __init__(self, name, energy):
        self.name = name
        self.energy = energy

    def is_tired(self):
        return self.energy <= 0


def make_critters():
    return [Critter("Spark", 0), Critter("Bolt", 0), Critter("Nova", 2)]


# Part 1: the bug. Removing from the list you are looping over.
critters = make_critters()
for c in critters:
    if c.is_tired():
        critters.remove(c)
print("Bug:", [c.name for c in critters])

# Part 2: build a new list of the ones to keep.
critters = make_critters()
awake = []
for c in critters:
    if not c.is_tired():
        awake.append(c)
critters = awake
print("New list:", [c.name for c in critters])

# Part 3: loop over a copy, remove from the original.
critters = make_critters()
for c in critters[:]:
    if c.is_tired():
        critters.remove(c)
print("Copy:", [c.name for c in critters])

# Try this: add a fourth critter, Zip, with energy 0, at the end of
# make_critters(). Which of the three parts still gives the right answer?
