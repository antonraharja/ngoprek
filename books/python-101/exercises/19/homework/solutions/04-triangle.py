# Homework 19, challenge -- solution: Right triangle.
#
# Run with: python exercises/19/homework/solutions/04-triangle.py

for row in range(1, 7):
    line = ""
    for star in range(1, row + 1):
        line = line + "*"
    print(line)
for row in range(6, 0, -1):
    line = ""
    for star in range(1, row + 1):
        line = line + "*"
    print(line)
