# Homework 15, problem 3 -- solution: Levels to go.
#
# Reads the player's level and prints how many levels are left until 50.
#
# Run with: python exercises/15/homework/solutions/03-levels-to-go.py

level = int(input("Your current level: "))

levels_left = 50 - level
print(f"{levels_left} levels to go until level 50.")
