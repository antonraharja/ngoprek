# Chapter 23 example: a dictionary of dictionaries with number keys,
# the shape of the Part 5 text adventure.
#
# Run with: python exercises/23/05-rooms.py

rooms = {
    1: {"name": "Forest Path", "exits": {"north": 2}},
    2: {"name": "Clearing", "exits": {"south": 1, "east": 3}},
    3: {"name": "Cave Entrance", "exits": {"west": 2}},
}

current = 1
print("You are at:", rooms[current]["name"])

current = rooms[current]["exits"]["north"]
print("You go north to:", rooms[current]["name"])

for direction in rooms[current]["exits"]:
    target = rooms[current]["exits"][direction]
    print(f"  {direction} leads to {rooms[target]['name']}")
