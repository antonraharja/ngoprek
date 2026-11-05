# Part 3 mini-project: Character Sheet -- finished version.
#
# Run with: python projects/02-character-sheet/finished.py

name = input("Name:  ")

char_class = input("Class: ")

level = int(input("Level: "))

hp = int(input("HP:    "))

mp = int(input("MP:    "))

power = hp + mp * 2 + level * 10

border = "+" + "-" * 38 + "+"

print(border)
print("| CHARACTER SHEET" + " " * 22 + "|")
print(border)
print(f"| Name : {name}")
print(f"| Class: {char_class}")
print(f"| Level: {level}")
print(f"| HP   : {hp}")
print(f"| MP   : {mp}")
print(f"| Power: {power}")
print(border)
