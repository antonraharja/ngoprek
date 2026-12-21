# Text Adventure -- main loop (finished).
#
# Run with: python projects/04-text-adventure/finished/main.py

import world

current_room_id = world.start_id
inventory = []

def describe(room):
    print(f"-- {room['name']} --")
    print(room["description"])
    if len(room["items"]) > 0:
        print("Items here: " + ", ".join(room["items"]))
    exit_names = []
    for direction in room["exits"]:
        exit_names.append(direction)
    print("Exits: " + ", ".join(exit_names))

def go(direction):
    # go assigns to current_room_id, so it needs the global line.
    global current_room_id
    room = world.rooms[current_room_id]
    if direction not in room["exits"]:
        print("You cannot go that way.")
        return
    current_room_id = room["exits"][direction]
    describe(world.rooms[current_room_id])

def take(item_name):
    # take only changes lists with .remove and .append, so it needs
    # no global line.
    room = world.rooms[current_room_id]
    if item_name not in room["items"]:
        print(f"There is no {item_name} here.")
        return False
    room["items"].remove(item_name)
    inventory.append(item_name)
    print(f"You pick up the {item_name}.")
    if item_name == "gold coin":
        print("You found the treasure! You win!")
        return True
    return False

def show_inventory():
    if len(inventory) == 0:
        print("You are carrying nothing.")
        return
    print("You are carrying: " + ", ".join(inventory))

def parse(line):
    # Split a typed line into a verb and the rest.
    # "take gold coin" gives "take" and "gold coin".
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
    elif verb == "":
        print("Type a command: look, go, take, inv or quit.")
    elif verb == "look":
        describe(world.rooms[current_room_id])
    elif verb == "go":
        if arg == "":
            print("Go where?")
        else:
            go(arg)
    elif verb == "take":
        if arg == "":
            print("Take what?")
        else:
            won = take(arg)
            if won:
                break
    elif verb == "inv" or verb == "inventory":
        show_inventory()
    else:
        print(f"I do not understand '{verb}'.")
