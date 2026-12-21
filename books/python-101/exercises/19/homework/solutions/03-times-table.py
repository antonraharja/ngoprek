# Homework 19, problem 3 -- solution: Times table.
#
# Run with: python exercises/19/homework/solutions/03-times-table.py

for row in range(1, 6):
    line = ""
    for col in range(1, 6):
        line = line + str(row * col) + "\t"
    print(line)
