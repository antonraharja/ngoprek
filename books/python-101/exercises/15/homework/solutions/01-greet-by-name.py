# Homework 15, problem 1 -- solution: Greet by name.
#
# Reads a first name, removes spaces around it, and greets the player.
#
# Run with: python exercises/15/homework/solutions/01-greet-by-name.py

name = input("First name: ").strip()
print(f"Hello, {name}!")
