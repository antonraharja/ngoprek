# Chapter 16 example: combining conditions with and, or, not.
#
# Run with: python exercises/16/03-and-or-not.py

level = 12
has_key = True

if level >= 10 and has_key:
    print("You can enter the dungeon.")

if level < 10 or not has_key:
    print("You are blocked.")
