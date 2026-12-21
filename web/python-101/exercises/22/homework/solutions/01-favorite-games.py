# Homework 22, problem 1 -- solution: Favorite games.
#
# Run with: python exercises/22/homework/solutions/01-favorite-games.py

games = ["Minecraft", "Roblox", "Terraria", "Stardew Valley", "Hades"]

for number, name in enumerate(games, 1):
    print(f"{number}. {name}")
