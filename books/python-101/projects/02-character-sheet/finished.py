# Part 3 mini-project: Character Sheet -- finished version.
#
# Asks five questions about a game character, works out a Power value,
# and prints a character sheet in a box. Values are padded with format
# specs so the right border lines up.
#
# Run with: python projects/02-character-sheet/finished.py

name = input("Name:  ").strip()
char_class = input("Class: ").strip()
level = int(input("Level: "))
hp = int(input("HP:    "))
mp = int(input("MP:    "))

power = hp + mp * 2 + level * 10

# The box is 40 characters wide: "+", 38 dashes, "+".
border = "+" + "-" * 38 + "+"
title = "CHARACTER SHEET"

# "| Name : " is 9 characters and " |" is 2, so each value gets
# 40 - 9 - 2 = 29 characters.
print(border)
print(f"| {title:36} |")
print(border)
print(f"| Name : {name:29} |")
print(f"| Class: {char_class:29} |")
print(f"| Level: {level:<29} |")
print(f"| HP   : {hp:<29} |")
print(f"| MP   : {mp:<29} |")
print(f"| Power: {power:<29} |")
print(border)
