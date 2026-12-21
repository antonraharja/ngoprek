# Chapter 21a example: reading a global, and changing a global list.
#
# Run with: python exercises/21/07-global-list.py

greeting = "Welcome"
inventory = []

def greet(name):
    # Reading a global needs no global line.
    print(f"{greeting}, {name}!")

def pick_up(item):
    # .append changes the list itself. The name inventory still points
    # at the same list, so no global line is needed.
    inventory.append(item)
    print(f"You pick up the {item}.")

greet("Keiko")
pick_up("torch")
pick_up("rope")
print(inventory)
