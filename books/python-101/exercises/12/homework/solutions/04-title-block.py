# Homework 12, challenge -- solution: Title block.
#
# Prints a title between dash borders sized with len().
#
# Run with: python exercises/12/homework/solutions/04-title-block.py

title = "INVENTORY"

width = len(title) + 6
border = "-" * width
middle = f"-- {title} --"

print(border)
print(middle)
print("Inside text goes here")
print(middle)
print(border)
