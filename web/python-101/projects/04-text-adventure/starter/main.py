# Text Adventure -- main loop (starter).
#
# The game runs as it is: it describes nothing yet, and only quit
# works. Write the functions in this order, running the game after
# each one:
#   1. describe(room), then the look command and the empty line
#   2. go(direction), then the go command
#   3. show_inventory(), then the inv (or inventory) command
#   4. take(item_name), then the take command and the win
#
# Run with: python projects/04-text-adventure/starter/main.py

import world

current_room_id = world.start_id
inventory = []

# Step 1: describe(room) prints:
#   -- <room's name> --
#   <room's description>
#   Items here: <items, separated by ", ">   (only if there are items)
#   Exits: <exit directions, separated by ", ">
def describe(room):
    print("(describe is not written yet)")

# Step 2: go(direction) looks the direction up in the current room's
# exits. If it is there, set current_room_id to the room it leads to
# and describe that room. If not, print "You cannot go that way."
# go assigns to current_room_id, so its first line must be:
#   global current_room_id
def go(direction):
    print("(go is not written yet)")

# Step 3: show_inventory() prints "You are carrying: " and the items,
# separated by ", ". If the inventory is empty, it prints
# "You are carrying nothing."
def show_inventory():
    print("(show_inventory is not written yet)")

# Step 4: take(item_name) checks whether item_name is in the current
# room's items list. If it is, remove it from the room, append it to
# inventory and print "You pick up the <item>." If not, print
# "There is no <item> here."
# If the item was the gold coin, also print
# "You found the treasure! You win!" and return True, so the main
# loop can end; return False in every other case.
def take(item_name):
    print("(take is not written yet)")
    return False

# Given: split a typed line into a verb and the rest.
# "take gold coin" gives "take" and "gold coin".
def parse(line):
    words = line.lower().split()
    if len(words) == 0:
        return "", ""
    verb = words[0]
    arg = " ".join(words[1:])
    return verb, arg

describe(world.rooms[current_room_id])

while True:
    line = input("> ")
    verb, arg = parse(line)

    if verb == "quit":
        print("Goodbye.")
        break
    # Add one elif for each command: look, go, take, inv.
    # An empty line (verb is "") prints
    # "Type a command: look, go, take, inv or quit."
    # For go with no direction (arg is ""), print "Go where?".
    # For take with no item, print "Take what?". Otherwise, if
    # take(arg) returns True, break out of the loop.
    else:
        print(f"I do not understand '{verb}'.")
