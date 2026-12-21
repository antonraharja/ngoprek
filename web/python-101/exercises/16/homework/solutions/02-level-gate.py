# Homework 16, problem 2 -- solution: Level gate.
#
# Run with: python exercises/16/homework/solutions/02-level-gate.py

level = 12
has_key = True

if level >= 10 and has_key:
    print("You can enter the dungeon.")
elif level < 10 and not has_key:
    print("Level too low and missing the key.")
elif level < 10:
    print("Level too low.")
else:
    print("Missing the key.")
