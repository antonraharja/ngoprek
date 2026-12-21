# Text Adventure -- world data (starter).
#
# main.py in this folder imports this file.
# Each room is a dictionary with name, description, exits, items.
# Exits map a direction to a room number. Items is a list of strings.
#
# Run with: python projects/04-text-adventure/starter/main.py

start_id = 1

rooms = {
    1: {
        "name": "Forest Path",
        "description": "You are on a moss covered forest path. Birdsong drifts on the air.",
        "exits": {"north": 2},
        "items": [],
    },
    2: {
        "name": "Clearing",
        "description": "A small clearing of wildflowers.",
        "exits": {"south": 1, "east": 3},
        "items": ["torch"],
    },
    3: {
        "name": "Cave Entrance",
        "description": "A cool, damp cave mouth leads down into the dark.",
        "exits": {"west": 2, "down": 4},
        "items": ["rope"],
    },
    4: {
        "name": "Treasure Chamber",
        "description": "Crystals glitter on the walls. A stone pedestal stands in the center.",
        "exits": {"up": 3},
        "items": ["gold coin"],
    },
}
