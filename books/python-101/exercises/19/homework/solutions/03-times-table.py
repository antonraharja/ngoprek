# Homework 19, problem 3 -- solution: Times table with headers.
#
# Run with: python exercises/19/homework/solutions/03-times-table.py

header = "x\t"
for col in range(1, 6):
    header = header + str(col) + "\t"
print(header)

for row in range(1, 6):
    line = str(row) + "\t"
    for col in range(1, 6):
        line = line + str(row * col) + "\t"
    print(line)
