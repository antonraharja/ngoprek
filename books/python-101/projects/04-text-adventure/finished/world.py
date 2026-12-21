# Text Adventure -- world data (finished).
#
# main.py in this folder imports this file.
#
# Run with: python projects/04-text-adventure/finished/main.py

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
