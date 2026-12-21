# Homework 19, challenge -- solution: Right-aligned triangle.
#
# Run with: python exercises/19/homework/solutions/04-triangle.py

# growing
for row in range(1, 7):
    line = ""
    for space in range(6 - row):
        line = line + " "
    for star in range(row):
        line = line + "*"
    print(line)

# shrinking
for row in range(6, 0, -1):
    line = ""
    for space in range(6 - row):
        line = line + " "
    for star in range(row):
        line = line + "*"
    print(line)
