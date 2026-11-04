# Part 3 mini-project: Character Sheet -- finished version.
#
# Run with: python projects/02-character-sheet/finished.py

print("Name:  ", end="")
name = input()

print("Class: ", end="")
class_ = input()

print("Level: ", end="")
level = int(input())

print("HP:    ", end="")
hp = int(input())

print("MP:    ", end="")
mp = int(input())

power = hp + mp * 2 + level * 10

border = "+" + "-" * 38 + "+"

print(border)
print("| CHARACTER SHEET" + " " * 22 + "|")
print(border)
print(f"| Name : {name}")
print(f"| Class: {class_}")
print(f"| Level: {level}")
print(f"| HP   : {hp}")
print(f"| MP   : {mp}")
print(f"| Power: {power}")
print(border)
