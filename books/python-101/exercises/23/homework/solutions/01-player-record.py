# Homework 23, problem 1 -- solution: Player record.
#
# Run with: python exercises/23/homework/solutions/01-player-record.py

player = {
    "name": "Keiko",
    "class": "Mage",
    "level": 7,
    "alive": True,
}

print("Keys:", len(player))
for key, value in player.items():
    print(key, value)
